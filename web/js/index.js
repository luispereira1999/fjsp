// VARIÁVEIS

const EXAMPLE_FOLDER = "/text"; // pasta com os dados da carpintaria
const WORK_FOLDER = "/work"; // pasta em memória onde o código C guarda os dados atuais
const UNDO_FOLDER = "/undo"; // pasta em memória com uma cópia dos dados antes de cada mudança: /undo/1, /undo/2...
const PLAN_FILE = "/work/plan.csv";
const MOVE_DURATION = 600; // milissegundos que as barras demoram a mudar de sítio
const TICK_WIDTH = 56; // espaço mínimo, em píxeis, para cada marca do eixo do tempo
const NUMBER_COLORS = 8;
const MAX_SUMMARY_NAMES = 8; // número de máquinas até ao qual cabem os nomes no resumo
const MAX_TIME = 200; // igual ao MAX_TIME do código C

const ATTEMPTS = [100, 1000, 20000]; // tentativas que se podem escolher (a última é igual ao MAX_ATTEMPTS do código C)
const BY_JOB_ID = 1; // proposta em que se pode escolher a ordem dos produtos
const IMPROVED_ID = 4; // proposta que usa as tentativas

// propostas de escalonamento, com os mesmos números do código C
const PROPOSALS = [
	{ id: BY_JOB_ID, name: "Produto a produto", text: "Planeia todos os passos de um produto antes de passar ao seguinte." },
	{ id: 2, name: "Sempre a mais rápida", text: "Planeia um passo de cada produto à vez, sempre na máquina mais rápida, mesmo que seja preciso esperar por ela." },
	{ id: 3, name: "Primeiro os demorados", text: "Dá prioridade aos produtos a que falta mais trabalho. Cada passo vai para a máquina que o acaba mais cedo." },
	{ id: IMPROVED_ID, name: "Por tentativas", text: "Testa até {tentativas} trocas, como cortar a mesa antes do armário, e fica com o plano mais rápido que encontrar." }
];

const decoder = new TextDecoder("windows-1252"); // codificação dos ficheiros .csv

let fjsp = null; // código C compilado
let jobs = [];
let machines = [];
let operations = [];
let executions = [];
let jobsOrder = []; // identificadores dos produtos, pela ordem escolhida na proposta "Produto a produto"
let plans = []; // plano de cada proposta
let previousTimes = []; // tempo de cada proposta antes da última mudança
let proposalID = IMPROVED_ID; // proposta que está a ser mostrada
let attempts = ATTEMPTS[ATTEMPTS.length - 1]; // tentativas escolhidas
let cells = []; // operações colocadas no plano dessa proposta
let fullTime = 0;
let pinnedJob = null; // produto destacado ao clicar na legenda
let undoOrders = []; // ordem dos produtos antes de cada mudança que se pode anular
let exampleData = null; // dados iniciais, para saber se há alguma coisa para repor
let animation = null;
let playedTime = null; // milissegundos já reproduzidos do plano, para continuar depois de uma pausa (null se não começou)
const visible = new Map(); // que parte de cada elemento se vê no ecrã, para saber quando mostrar o resumo

const play = document.getElementById("play");
const proposals = document.getElementById("proposals");
const proposalText = document.getElementById("proposalText");
const attemptsGroup = document.getElementById("attempts");
const stats = document.getElementById("stats");
const message = document.getElementById("message");
const legend = document.getElementById("legend");
const gantt = document.getElementById("gantt");
const effect = document.getElementById("effect");
const planTable = document.getElementById("planTable");
const editorTable = document.getElementById("editorTable");
const summary = document.getElementById("summary");
const summaryProposals = document.getElementById("summaryProposals");
const summaryGantt = document.getElementById("summaryGantt");
const undoButtons = [document.getElementById("undo"), document.getElementById("summaryUndo")];
const reset = document.getElementById("reset");
const tooltip = document.getElementById("tooltip");


// CHAMAR FUNÇÕES

start();


// DECLARAR FUNÇÕES

async function start() {
	if (typeof createFjsp === "undefined") {
		showMessage("Falta compilar o código C. Corre: docker compose up --build");
		return;
	}

	fjsp = await createFjsp();
	fjsp.FS.mkdir(WORK_FOLDER);

	play.addEventListener("click", () => animation ? pausePlan() : playPlan());
	document.getElementById("insertJob").addEventListener("click", () => insertItem("insertJob_Web", "Produto", jobs));
	document.getElementById("insertMachine").addEventListener("click", () => insertItem("insertMachine_Web", "Máquina", machines));
	undoButtons.forEach(button => button.addEventListener("click", undo));
	reset.addEventListener("click", () => change(loadExample));
	window.addEventListener("resize", fitGantt);
	window.addEventListener("scroll", hideTooltip, true);
	window.visualViewport.addEventListener("resize", placeMessage);
	window.visualViewport.addEventListener("scroll", placeMessage);

	createAttempts();
	loadExample();
	update();
	watchSummary();
}


/* ligação ao código C */

// chamar uma função do código C, com números, texto ou listas de números
function call(name, ...args) {
	const types = args.map(arg => typeof arg === "number" ? "number" : "array");
	const values = args.map(arg => typeof arg === "number" ? arg : toBytes(arg));

	return fjsp.ccall(name, "number", types, values);
}

// texto para a codificação do código C, terminado em 0 como as strings em C, ou uma lista de números para um int[]
function toBytes(text) {
	if (Array.isArray(text)) {
		return new Uint8Array(new Int32Array(text).buffer);
	}

	const bytes = Array.from(text, character => character.charCodeAt(0) > 255 ? 63 : character.charCodeAt(0));

	return new Uint8Array([...bytes, 0]);
}

function readLines(fileName) {
	return decoder.decode(fjsp.FS.readFile(fileName)).split(/\r?\n/).filter(line => line !== "");
}

// ler um .csv sem o cabeçalho (o nome é sempre a última coluna)
function readRows(fileName) {
	return readLines(`${WORK_FOLDER}/${fileName}`).slice(1).map(line => line.split(";"));
}

function readData() {
	call("saveData_Web", WORK_FOLDER);

	const toItem = row => ({ id: Number(row[0]), name: row.slice(1).join(";") });
	const byId = (x, y) => x.id - y.id;

	jobs = readRows("jobs.csv").map(toItem).sort(byId);
	machines = readRows("machines.csv").map(toItem).sort(byId);
	operations = readRows("operations.csv")
		.map(row => ({ id: Number(row[0]), jobID: Number(row[1]), position: Number(row[2]), name: row.slice(3).join(";") }))
		.sort((x, y) => x.jobID - y.jobID || x.position - y.position || x.id - y.id);
	executions = readRows("executions.csv")
		.map(row => ({ operationID: Number(row[0]), machineID: Number(row[1]), runtime: Number(row[2]) }))
		.sort((x, y) => x.operationID - y.operationID || x.machineID - y.machineID);

	// tirar da ordem os produtos removidos e pôr os novos no fim
	const ids = jobs.map(job => job.id);
	jobsOrder = [...jobsOrder.filter(id => ids.includes(id)), ...ids.filter(id => !jobsOrder.includes(id))];
}

// criar o plano de uma proposta no código C e lê-lo
function createPlan(proposal) {
	const time = call("createPlan_Web", PLAN_FILE, proposal.id, attempts, jobsOrder, jobsOrder.length);

	// -1 se não couber nos limites do plano e 0 se não houver operações
	if (time < 1) {
		return { time, cells: [] };
	}

	// Maquina 1, Trabalho 1 - Operacao 1, 0, 4
	const lines = readLines(PLAN_FILE).map(line => {
		const [machineID, jobID, operationID, initialTime, finalTime] = line.match(/\d+/g).map(Number);
		return { machineID, jobID, operationID, initialTime, finalTime };
	});

	return { time, cells: lines };
}

// usar o plano da proposta escolhida
function choosePlan() {
	const plan = plans[PROPOSALS.findIndex(proposal => proposal.id === proposalID)];

	cells = plan.cells;
	fullTime = plan.time;
}


/* ações */

function loadExample() {
	pinnedJob = null;
	jobsOrder = [];

	return call("loadData_Web", EXAMPLE_FOLDER);
}

// mudar os dados com uma função que diz se funcionou, guardando antes uma cópia para se poder anular
function change(action, rebuildEditor = true, changesTime = true) {
	const folder = `${UNDO_FOLDER}/${undoOrders.length + 1}`;
	const order = jobsOrder;

	fjsp.FS.mkdirTree(folder);
	call("saveData_Web", folder);

	if (!action()) {
		return false;
	}

	undoOrders.push(order);
	update(rebuildEditor, changesTime);

	return true;
}

function undo() {
	call("loadData_Web", `${UNDO_FOLDER}/${undoOrders.length}`);
	jobsOrder = undoOrders.pop();
	update();
}

// trocar um produto com o que está antes (-1) ou depois (1) na ordem de produção
function moveJob(jobID, step) {
	const index = jobsOrder.indexOf(jobID);
	const order = [...jobsOrder];

	order[index] = jobsOrder[index + step];
	order[index + step] = jobID;
	jobsOrder = order;

	return true;
}

// refazer o plano e a página depois de mudar os dados
function update(rebuildEditor = true, changesTime = true) {
	readData();

	if (changesTime) {
		previousTimes = plans.map(plan => plan.time);
	}
	plans = PROPOSALS.map(createPlan);

	showProposals();

	if (rebuildEditor) {
		showEditor();
	}
	showPlan();
	showEffect();
	showButtons();
	toggleSummary();
}

// mostrar o plano da proposta escolhida
function showPlan() {
	stopPlan();
	choosePlan();

	const positions = getBarPositions();
	showLegend();
	showGantt();
	moveBars(positions);
	showSummaryGantt();

	showChosenProposal();
	showStats();
	showWarnings();
	showPlanTable();
	showChosen();
}

function insertItem(functionName, name, items) {
	const ids = items.map(item => item.id);
	let id = 1;
	while (ids.includes(id)) {
		id++;
	}

	if (!change(() => call(functionName, `${name} ${id}`))) {
		showMessage("Já tens o máximo de 20 máquinas.");
	}
}

function changeRuntime(input, operationID, machineID) {
	const text = input.value.trim();
	const runtime = text === "" ? 0 : Number(text);

	if (!Number.isInteger(runtime) || runtime < 0 || runtime > MAX_TIME) {
		input.value = getRuntime(operationID, machineID) || "";
		showMessage(`O tempo tem de ser um número inteiro entre 1 e ${MAX_TIME}.`);
		return;
	}

	input.value = runtime || "";
	if (runtime === (getRuntime(operationID, machineID) || 0)) {
		return;
	}

	change(() => call("setRuntime_Web", operationID, machineID, runtime), false); // não refazer a tabela, para não perder o cursor
}

function changeName(input, functionName, item) {
	const name = input.value.trim();

	if (name === "" || name === item.name) {
		input.value = item.name;
		return;
	}

	item.name = name;
	change(() => call(functionName, item.id, name), false, false); // o nome não muda o tempo
}

// percorrer o plano desde o início, ou desde a pausa, até ao fim
function playPlan() {
	if (cells.length === 0) {
		return;
	}

	if (playedTime === null) {
		const line = createElement("div", "gantt__playhead");
		line.append(createElement("span", "gantt__playhead-time"));
		gantt.querySelector(".gantt__lines").append(line);
		playedTime = 0;
	}

	const playhead = gantt.querySelector(".gantt__playhead");
	const time = playhead.querySelector(".gantt__playhead-time");
	const bars = [...gantt.querySelectorAll(".gantt__bar")];
	const duration = Math.min(Math.max(fullTime * 250, 3000), 12000);
	const startTime = performance.now() - playedTime;

	play.textContent = "Pausar";
	play.parentElement.classList.add("options--playing");

	// no telemóvel, o gráfico fica abaixo do botão e fora do ecrã
	const reducedMotion = matchMedia("(prefers-reduced-motion: reduce)").matches;
	gantt.scrollIntoView({ block: "nearest", behavior: reducedMotion ? "auto" : "smooth" });

	const step = now => {
		playedTime = Math.max(now - startTime, 0);
		const current = Math.min(playedTime / duration, 1) * fullTime;

		playhead.style.left = `${current / fullTime * 100}%`;
		time.textContent = Math.floor(current);

		bars.forEach((bar, index) => {
			const { initialTime, finalTime } = cells[index];
			const done = Math.min(Math.max((current - initialTime) / (finalTime - initialTime), 0), 1);
			bar.style.clipPath = `inset(0 ${(1 - done) * 100}% 0 0)`;
		});

		if (current < fullTime) {
			animation = requestAnimationFrame(step);
		} else {
			stopPlan();
		}
	};

	animation = requestAnimationFrame(step);
}

// congelar o plano na hora em que está
function pausePlan() {
	cancelAnimationFrame(animation);
	animation = null;
	play.textContent = "Continuar";
}

// acabar a reprodução e voltar a mostrar o plano completo
function stopPlan() {
	cancelAnimationFrame(animation);
	animation = null;
	playedTime = null;
	play.textContent = "Reproduzir plano";
	play.parentElement.classList.remove("options--playing");
	gantt.querySelector(".gantt__playhead")?.remove();
	gantt.querySelectorAll(".gantt__bar").forEach(bar => bar.style.clipPath = "");
}


/* mostrar */

// mostrar as propostas na secção do plano e no resumo
function showProposals() {
	const times = plans.map(plan => plan.time).filter(time => time > 0);
	const bestTime = Math.min(...times);
	const worstTime = Math.max(...times);

	[proposals, summaryProposals].forEach(list => list.replaceChildren(...PROPOSALS.map((proposal, index) => {
		const { time } = plans[index];
		const previousTime = previousTimes[index];
		const item = createElement("button", "proposal");
		const value = createElement("span", "proposal__value");
		const track = createElement("span", "proposal__track");
		const bar = track.appendChild(createElement("span", "proposal__bar"));

		item.type = "button";
		if (hasChanged(previousTime, time)) {
			value.append(createElement("span", "proposal__previous", `${previousTime > 0 ? previousTime : "–"} →`));
		}
		value.append(createElement("span", "proposal__time", time > 0 ? `${time} h` : "–"));
		// em caso de empate, a etiqueta aparece em todas as que empatam (e em nenhuma se forem todas iguais)
		if (bestTime < worstTime && time === bestTime) {
			item.classList.add("proposal--best");
			value.append(createElement("span", "proposal__label", "Melhor tempo"));
		} else if (bestTime < worstTime && time === worstTime) {
			item.classList.add("proposal--worst");
			value.append(createElement("span", "proposal__label", "Pior tempo"));
		}
		if (time > 0 && time === previousTime) {
			value.append(createElement("span", "proposal__same", "igual"));
		}
		bar.style.width = time > 0 ? `${time / worstTime * 100}%` : 0;
		item.append(createElement("span", "proposal__name", proposal.name), value, track);

		item.addEventListener("click", () => {
			proposalID = proposal.id;
			showPlan();
		});

		return item;
	})));
}

function showChosenProposal() {
	for (const list of [proposals, summaryProposals]) {
		PROPOSALS.forEach((proposal, index) => list.children[index].setAttribute("aria-pressed", proposal.id === proposalID));
	}
	proposalText.textContent = PROPOSALS.find(proposal => proposal.id === proposalID).text.replace("{tentativas}", formatNumber(attempts));
	attemptsGroup.hidden = proposalID !== IMPROVED_ID;
}

// botões para escolher as tentativas. Não mudam os dados, por isso não contam para anular
function createAttempts() {
	const buttons = ATTEMPTS.map(number => {
		const button = createElement("button", "button button--small", formatNumber(number));

		button.type = "button";
		button.setAttribute("aria-pressed", number === attempts);
		button.addEventListener("click", () => {
			if (number === attempts) {
				return;
			}

			attempts = number;
			buttons.forEach((item, index) => item.setAttribute("aria-pressed", ATTEMPTS[index] === attempts));
			update(false);
		});

		return button;
	});

	attemptsGroup.append(...buttons);
}

// dizer aos leitores de ecrã o efeito da última mudança na proposta escolhida
function showEffect() {
	const index = PROPOSALS.findIndex(proposal => proposal.id === proposalID);
	const time = plans[index].time;
	const previousTime = previousTimes[index];

	if (hasChanged(previousTime, time)) {
		effect.textContent = `${PROPOSALS[index].name}: ${getHours(previousTime)} antes, ${getHours(time)} agora.`;
	} else {
		effect.textContent = time > 0 && previousTime !== undefined ? `${PROPOSALS[index].name}: igual, ${getHours(time)}.` : "";
	}
}

// só se pode anular ou repor quando há mudanças
function showButtons() {
	const data = JSON.stringify([jobs, machines, operations, executions, jobsOrder]);
	exampleData ??= data; // os primeiros dados são os do exemplo

	undoButtons.forEach(button => button.disabled = undoOrders.length === 0);
	reset.disabled = data === exampleData;
}

function showStats() {
	const minTime = call("getMinTime_Web");
	const busyTime = cells.reduce((sum, cell) => sum + cell.finalTime - cell.initialTime, 0);
	const occupation = cells.length ? Math.round(busyTime / (fullTime * machines.length) * 100) : 0;

	const items = [
		["Mínimo teórico", minTime > 0 ? `${minTime} h` : "–", "nenhum plano pode demorar menos"],
		["Passos no plano", cells.length, `em ${jobs.length} ${jobs.length === 1 ? "produto" : "produtos"}`],
		["Ocupação das máquinas", `${occupation}%`, "do tempo estão a trabalhar, em média"]
	];

	stats.replaceChildren(...items.map(([name, value, note]) => {
		const item = createElement("div");
		item.append(createElement("dt", "stats__name", name), createElement("dd", "stats__value", value), createElement("dd", "stats__note", note));
		return item;
	}));
}

function showWarnings() {
	const empty = operations.filter(isEmpty);

	if (fullTime === -1) {
		showMessage(`Esta proposta não cabe em ${MAX_TIME} horas. Diminui os tempos ou remove passos.`);
	} else if (empty.length === 1) {
		const job = jobs.find(item => item.id === empty[0].jobID);
		showMessage(`O passo ${empty[0].name} (${job.name}) não tem horas, por isso ficou fora do plano. Escreve na tabela quanto demora em pelo menos uma máquina.`);
	} else if (empty.length > 1) {
		showMessage(`Há ${empty.length} passos sem horas, por isso ficaram fora do plano. Escreve na tabela quanto demora cada um em pelo menos uma máquina.`);
	} else {
		showMessage("");
	}
}

function showMessage(text) {
	message.textContent = text;
	message.hidden = text === "";
}

// subir o aviso quando o teclado do telemóvel tapa o fundo da página
function placeMessage() {
	const { height, offsetTop, scale } = window.visualViewport;
	const covered = Math.max(window.innerHeight - height * scale - offsetTop, 0);

	message.style.marginBottom = `${covered}px`;
}

function showLegend() {
	if (!jobs.some(job => job.id === pinnedJob)) {
		pinnedJob = null;
	}

	const showsOrder = proposalID === BY_JOB_ID;
	const legendJobs = showsOrder ? jobsOrder.map(id => jobs.find(job => job.id === id)) : jobs;

	legend.classList.toggle("legend--order", showsOrder);
	legend.replaceChildren(...legendJobs.map((job, index) => {
		const group = createElement("div", "legend__job");
		const item = createElement("button", `legend__item ${getColor(job.id)}`);
		const earlier = `earlier-${job.id}`;
		const later = `later-${job.id}`;
		item.type = "button";
		item.setAttribute("aria-pressed", job.id === pinnedJob);
		item.append(createElement("span", "legend__color"), job.name);

		item.addEventListener("click", () => {
			pinnedJob = pinnedJob === job.id ? null : job.id;
			legend.querySelectorAll(".legend__item").forEach((child, index) => child.setAttribute("aria-pressed", legendJobs[index].id === pinnedJob));
			focusJob(pinnedJob);
		});
		item.addEventListener("pointerenter", () => focusJob(job.id));
		item.addEventListener("pointerleave", () => focusJob(pinnedJob));

		group.append(item);
		if (showsOrder) {
			group.prepend(createIconButton("←", `Antecipar ${job.name}`, () => moveJob(job.id, -1), [earlier, later], index === 0));
			group.append(createIconButton("→", `Adiar ${job.name}`, () => moveJob(job.id, 1), [later, earlier], index === jobs.length - 1));
		}

		return group;
	}));

	if (showsOrder && jobs.length > 0) {
		legend.prepend(createElement("span", "legend__label", "Ordem"));
	}
}

function showGantt() {
	hideTooltip();

	if (cells.length === 0) {
		gantt.replaceChildren(createElement("p", "gantt__empty", "Não há nenhum passo para mostrar."));
		return;
	}

	const lines = createElement("div", "gantt__lines");
	const axis = createElement("div", "gantt__axis");

	const rows = machines.map(machine => {
		const row = createElement("div", "gantt__row");
		const track = createElement("div", "gantt__track");
		const name = createElement("div", "gantt__machine", machine.name);
		name.title = machine.name;

		// as células já vêm ordenadas por máquina, tal como as linhas
		track.append(...cells.filter(cell => cell.machineID === machine.id).map(createBar));
		row.append(name, track);
		return row;
	});

	gantt.replaceChildren(lines, ...rows, axis);
	fitGantt();
	focusJob(pinnedJob);
}

// ajustar à largura do gráfico as marcas do eixo e o texto das barras
function fitGantt() {
	if (cells.length === 0) {
		return;
	}

	const lines = gantt.querySelector(".gantt__lines");
	const axis = gantt.querySelector(".gantt__axis");

	lines.querySelectorAll(".gantt__line").forEach(line => line.remove());
	axis.replaceChildren();

	for (const time of getTicks(lines.clientWidth)) {
		const line = createElement("div", "gantt__line");
		const tick = createElement("span", "gantt__tick", `${time} h`);
		line.style.left = tick.style.left = `${time / fullTime * 100}%`;
		lines.append(line);
		axis.append(tick);
	}

	fitLabels();
}

function createBar(cell) {
	const operation = operations.find(item => item.id === cell.operationID);
	const job = jobs.find(item => item.id === cell.jobID);
	const machine = machines.find(item => item.id === cell.machineID);
	const duration = cell.finalTime - cell.initialTime;
	const time = `Da hora ${cell.initialTime} à hora ${cell.finalTime}`;

	const bar = createElement("button", `gantt__bar ${getColor(cell.jobID)}`);
	bar.type = "button";
	bar.dataset.job = cell.jobID;
	bar.dataset.operation = cell.operationID;
	bar.dataset.label = `${job.name} · ${operation.name}`;
	bar.dataset.shortLabel = operation.name;
	bar.style.left = `calc(${cell.initialTime / fullTime * 100}% + 1px)`;
	bar.style.width = `calc(${duration / fullTime * 100}% - 2px)`;
	bar.setAttribute("aria-label", `${job.name}, ${operation.name}, ${machine.name}. ${time}`);

	const show = () => {
		focusJob(cell.jobID);
		showTooltip(bar, `${job.name} · ${operation.name}`, `${machine.name}, ${duration} h`, time);
	};
	const hide = () => {
		focusJob(pinnedJob);
		hideTooltip();
	};

	bar.addEventListener("pointerenter", show);
	bar.addEventListener("focus", show);
	bar.addEventListener("pointerleave", hide);
	bar.addEventListener("blur", hide);

	return bar;
}

function getBarPositions() {
	return new Map([...gantt.querySelectorAll(".gantt__bar")].map(bar => [bar.dataset.operation, bar.getBoundingClientRect()]));
}

// levar cada barra do sítio onde estava no plano anterior até ao novo
function moveBars(positions) {
	if (matchMedia("(prefers-reduced-motion: reduce)").matches) {
		return;
	}

	for (const bar of gantt.querySelectorAll(".gantt__bar")) {
		const before = positions.get(bar.dataset.operation);
		const after = bar.getBoundingClientRect();

		if (before && (before.left !== after.left || before.top !== after.top || before.width !== after.width)) {
			bar.animate([
				{ transform: `translate(${before.left - after.left}px, ${before.top - after.top}px)`, width: `${before.width}px` },
				{ transform: "none", width: `${after.width}px` }
			], { duration: MOVE_DURATION, easing: "ease-in-out" });
		}
	}
}

// escrever em cada barra só o texto que cabe
function fitLabels() {
	for (const bar of gantt.querySelectorAll(".gantt__bar")) {
		for (const text of [bar.dataset.label, bar.dataset.shortLabel, ""]) {
			bar.textContent = text;
			if (bar.scrollWidth <= bar.clientWidth) {
				break;
			}
		}
	}
}

function focusJob(jobID) {
	gantt.classList.toggle("gantt--focus", jobID !== null);

	for (const bar of gantt.querySelectorAll(".gantt__bar")) {
		bar.classList.toggle("gantt__bar--focus", Number(bar.dataset.job) === jobID);
	}
}

// gráfico em miniatura, só com as barras
function showSummaryGantt() {
	summaryGantt.classList.toggle("summary__gantt--many", machines.length > MAX_SUMMARY_NAMES);

	summaryGantt.replaceChildren(...machines.map(machine => {
		const row = createElement("div", "summary__row");
		const track = createElement("div", "summary__track");

		for (const cell of cells.filter(cell => cell.machineID === machine.id)) {
			const bar = track.appendChild(createElement("div", `summary__bar ${getColor(cell.jobID)}`));
			bar.style.left = `${cell.initialTime / fullTime * 100}%`;
			bar.style.width = `calc(${(cell.finalTime - cell.initialTime) / fullTime * 100}% - 1px)`;
		}

		row.append(createElement("div", "summary__machine", machine.name), track);
		return row;
	}));
}

function watchSummary() {
	const observer = new IntersectionObserver(entries => {
		entries.forEach(entry => visible.set(entry.target, entry.intersectionRatio));
		toggleSummary();
	}, { threshold: [0, 0.5] });

	[proposals, gantt.parentElement, editorTable].forEach(element => observer.observe(element));
}

// mostrar o resumo quando a tabela dos tempos está no ecrã e as propostas não. Antes da primeira mudança, espera até
// se ver menos de metade do gráfico; depois aparece logo, para se ver o efeito
function toggleSummary() {
	const showsGantt = visible.get(gantt.parentElement) >= 0.5 && previousTimes.length === 0;

	summary.hidden = !visible.get(editorTable) || visible.get(proposals) > 0 || showsGantt;
}

function showTooltip(target, value, ...texts) {
	tooltip.replaceChildren(createElement("div", "tooltip__value", value), ...texts.map(text => createElement("div", "", text)));
	tooltip.hidden = false;

	const box = target.getBoundingClientRect();
	const left = box.left + box.width / 2 - tooltip.offsetWidth / 2;
	const top = box.top - tooltip.offsetHeight - 8;

	tooltip.style.left = `${Math.min(Math.max(left, 8), document.documentElement.clientWidth - tooltip.offsetWidth - 8)}px`;
	tooltip.style.top = `${top < 8 ? box.bottom + 8 : top}px`;
}

function hideTooltip() {
	tooltip.hidden = true;
}

function showPlanTable() {
	const head = createElement("thead");
	const body = createElement("tbody");

	head.append(createRow("th", ["Máquina", "Produto", "Passo", "Início", "Fim"]));
	body.append(...cells.map(cell => createRow("td", [
		machines.find(machine => machine.id === cell.machineID).name,
		jobs.find(job => job.id === cell.jobID).name,
		operations.find(operation => operation.id === cell.operationID).name,
		`${cell.initialTime} h`,
		`${cell.finalTime} h`
	])));

	planTable.replaceChildren(head, body);
}

function showEditor() {
	const head = createElement("thead");
	const headRow = createElement("tr");

	headRow.append(createElement("th", "table__first", "Passo"));
	machines.forEach((machine, index) => {
		const cell = createElement("th");
		const content = createElement("div", "table__machine");
		content.append(
			createNameInput("updateMachine_Web", machine, "Nome da máquina"),
			createIconButton("×", `Remover ${machine.name}`, () => call("deleteMachine_Web", machine.id), [
				`deleteMachine-${machine.id}`,
				`deleteMachine-${machines[index + 1]?.id}`,
				`deleteMachine-${machines[index - 1]?.id}`,
				"insertMachine"
			])
		);
		cell.append(content);
		headRow.append(cell);
	});
	headRow.append(createElement("th"));
	head.append(headRow);

	editorTable.replaceChildren(head, ...jobs.map(createJobGroup));
}

function createJobGroup(job, index) {
	const group = createElement("tbody", getColor(job.id));
	const jobRow = createElement("tr", "table__job");
	const jobName = createElement("th", "table__first");
	const content = createElement("div", "table__name");
	const buttons = createElement("td");

	content.append(createElement("span", "legend__color"), createNameInput("updateJob_Web", job, "Nome do produto"));
	jobName.append(content);

	buttons.colSpan = machines.length + 1;
	buttons.append(
		createButton("Adicionar passo", "button--small", () => call("insertOperation_Web", job.id, "Novo passo"), [`insertOperation-${job.id}`]),
		" ",
		createButton("Remover produto", "button--small", () => call("deleteJob_Web", job.id), [
			`deleteJob-${job.id}`,
			`deleteJob-${jobs[index + 1]?.id}`,
			`deleteJob-${jobs[index - 1]?.id}`,
			"insertJob"
		])
	);
	jobRow.append(jobName, buttons);
	group.append(jobRow);

	const jobOperations = getOperations(job.id);

	jobOperations.forEach((operation, index) => {
		const row = createElement("tr");
		const name = createElement("td", "table__first");
		const actions = createElement("td");
		const previous = jobOperations[index - 1];
		const next = jobOperations[index + 1];
		const swap = other => call("updateOperation_Position_Web", job.id, operation.id, other.id);
		const label = `${operation.name} (${job.name})`;
		const up = `up-${operation.id}`;
		const down = `down-${operation.id}`;

		name.append(createNameInput("updateOperation_Web", operation, "Nome do passo", "input--operation"));
		row.append(name, ...machines.map(machine => createRuntimeCell(operation, machine, label)));

		actions.append(
			createIconButton("↑", `Antecipar ${label}`, () => swap(previous), [up, down], !previous),
			createIconButton("↓", `Adiar ${label}`, () => swap(next), [down, up], !next),
			createIconButton("×", `Remover ${label}`, () => call("deleteOperation_Web", operation.id), [
				`deleteOperation-${operation.id}`,
				`deleteOperation-${next?.id}`,
				`deleteOperation-${previous?.id}`,
				`insertOperation-${job.id}`
			])
		);
		row.append(actions);
		group.append(row);
	});

	return group;
}

function createRuntimeCell(operation, machine, label) {
	const cell = createElement("td");
	const input = createElement("input", "input input--runtime");

	input.inputMode = "numeric";
	input.autocomplete = "off";
	input.value = getRuntime(operation.id, machine.id) || "";
	input.dataset.operation = operation.id;
	input.dataset.machine = machine.id;
	input.setAttribute("aria-label", `Horas de ${label} em ${machine.name}`);
	input.addEventListener("change", () => changeRuntime(input, operation.id, machine.id));

	cell.append(input);
	return cell;
}

function createNameInput(functionName, item, label, className = "input--name") {
	const input = createElement("input", `input ${className}`);

	input.value = item.name;
	input.maxLength = 40;
	input.autocomplete = "off";
	input.setAttribute("aria-label", label);
	input.addEventListener("change", () => changeName(input, functionName, item));

	return input;
}

function createIconButton(text, label, action, ids, disabled = false) {
	const button = createButton(text, "button--icon", action, ids);

	button.title = label;
	button.disabled = disabled;
	button.setAttribute("aria-label", label);

	return button;
}

// botão que muda os dados e refaz o plano. O primeiro id é o dele e os outros são os dos botões que ficam com o foco
// se ele já não se puder usar, porque a tabela é refeita e o foco do teclado perdia-se
function createButton(text, className, action, ids) {
	const button = createElement("button", `button ${className}`, text);

	button.type = "button";
	button.id = ids[0];
	button.addEventListener("click", () => {
		change(action);
		ids.map(id => document.getElementById(id)).find(item => item && !item.disabled)?.focus();
	});

	return button;
}

// pintar os tempos escolhidos no plano e marcar os passos sem horas
function showChosen() {
	const empty = operations.filter(isEmpty).map(operation => operation.id);

	for (const input of editorTable.querySelectorAll(".input--runtime")) {
		const chosen = cells.some(cell => cell.operationID === Number(input.dataset.operation) && cell.machineID === Number(input.dataset.machine));
		input.classList.toggle("input--chosen", chosen);
		input.classList.toggle("input--empty", empty.includes(Number(input.dataset.operation)));
	}
}


/* auxiliares */

function getOperations(jobID) {
	return operations.filter(operation => operation.jobID === jobID);
}

// se nenhuma máquina tem horas para uma operação
function isEmpty(operation) {
	return !executions.some(execution => execution.operationID === operation.id);
}

function getRuntime(operationID, machineID) {
	return executions.find(execution => execution.operationID === operationID && execution.machineID === machineID)?.runtime;
}

// se o tempo de uma proposta mudou (0 e -1 mostram-se da mesma maneira, porque não há plano)
function hasChanged(previousTime, time) {
	return previousTime !== undefined && Math.max(previousTime, 0) !== Math.max(time, 0);
}

// 1000 e 20 000, com um espaço que não deixa partir o número em duas linhas
function formatNumber(number) {
	return number < 10000 ? `${number}` : `${number}`.replace(/(?=\d{3}$)/, "\u00a0");
}

function getHours(time) {
	return time > 0 ? `${time} h` : "sem plano";
}

// cada produto fica sempre com a mesma cor
function getColor(jobID) {
	return jobID <= NUMBER_COLORS ? `job-${jobID}` : "job-other";
}

// marcas do eixo do tempo que cabem na largura, com o fim do plano incluído
function getTicks(width) {
	const maxTicks = Math.min(Math.max(Math.floor(width / TICK_WIDTH), 4), 12);
	const step = [1, 2, 5, 10, 20, 50].find(value => fullTime / value <= maxTicks);
	const ticks = [];

	for (let time = 0; time <= fullTime - step * 0.6; time += step) {
		ticks.push(time);
	}

	return [...ticks, fullTime];
}

function createRow(tag, texts) {
	const row = createElement("tr");
	row.append(...texts.map(text => createElement(tag, "", text)));
	return row;
}

function createElement(tag, className = "", text = "") {
	const element = document.createElement(tag);
	element.className = className;
	element.textContent = text;
	return element;
}
