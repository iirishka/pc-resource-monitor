import "./styles.css";

type GeneralInfo = {
    time: string;
    uptime: string;
    users: number;
    loadAverage: [number, number, number];
};

type TasksInfo = {
    total: number;
    running: number;
    sleeping: number;
    stopped: number;
    zombie: number;
};

type CpuInfo = {
    user: number;
    system: number;
    nice: number;
    idle: number;
    iowait: number;
    hi: number;
    si: number;
    steal: number;
};

type MemoryInfo = {
    total: number;
    free: number;
    used: number;
    buffCache: number;
    available: number;
};

type SwapInfo = {
    total: number;
    free: number;
    used: number;
};

type ProcessInfo = {
    pid: number;
    user: string;
    priority: string;
    nice: string;
    virtualMemory: number;
    residentMemory: number;
    sharedMemory: number;
    state: string;
    cpuPercent: number;
    memoryPercent: number;
    time: string;
    command: string;
};

type MetricsResponse = {
    general: GeneralInfo;
    tasks: TasksInfo;
    cpu: CpuInfo;
    ram: MemoryInfo;
    swap: SwapInfo;
    processes: ProcessInfo[];
};

// const API_URL = "/mock/metrics.json";
const API_URL = "/api/metrics";
const REFRESH_INTERVAL_MS = 1000;

class Dashboard {
    private readonly connectionStatus: HTMLElement;

    private readonly generalTime: HTMLElement;
    private readonly generalUptime: HTMLElement;
    private readonly generalUsers: HTMLElement;
    private readonly loadAverage1m: HTMLElement;
    private readonly loadAverage5m: HTMLElement;
    private readonly loadAverage15m: HTMLElement;

    private readonly tasksTotal: HTMLElement;
    private readonly tasksRunning: HTMLElement;
    private readonly tasksSleeping: HTMLElement;
    private readonly tasksStopped: HTMLElement;
    private readonly tasksZombie: HTMLElement;

    private readonly cpuUsed: HTMLElement;
    private readonly cpuUsedBar: HTMLElement;
    private readonly cpuUser: HTMLElement;
    private readonly cpuSystem: HTMLElement;
    private readonly cpuNice: HTMLElement;
    private readonly cpuIdle: HTMLElement;
    private readonly cpuIowait: HTMLElement;
    private readonly cpuIrq: HTMLElement;
    private readonly cpuSoftirq: HTMLElement;
    private readonly cpuSteal: HTMLElement;

    private readonly memoryUsedPercent: HTMLElement;
    private readonly memoryUsedBar: HTMLElement;
    private readonly memoryTotal: HTMLElement;
    private readonly memoryUsed: HTMLElement;
    private readonly memoryFree: HTMLElement;
    private readonly memoryBuffCache: HTMLElement;
    private readonly memoryAvailable: HTMLElement;

    private readonly swapUsedPercent: HTMLElement;
    private readonly swapUsedBar: HTMLElement;
    private readonly swapTotal: HTMLElement;
    private readonly swapUsed: HTMLElement;
    private readonly swapFree: HTMLElement;

    private readonly processTableBody: HTMLElement;

    private timerId: number | null = null;

    public constructor() {
        this.connectionStatus = this.getElement("connection-status");

        this.generalTime = this.getElement("general-time");
        this.generalUptime = this.getElement("general-uptime");
        this.generalUsers = this.getElement("general-users");
        this.loadAverage1m = this.getElement("load-average-1m");
        this.loadAverage5m = this.getElement("load-average-5m");
        this.loadAverage15m = this.getElement("load-average-15m");
        this.tasksTotal = this.getElement("tasks-total");
        this.tasksRunning = this.getElement("tasks-running");
        this.tasksSleeping = this.getElement("tasks-sleeping");
        this.tasksStopped = this.getElement("tasks-stopped");
        this.tasksZombie = this.getElement("tasks-zombie");

        this.cpuUsed = this.getElement("cpu-used");
        this.cpuUsedBar = this.getElement("cpu-used-bar");
        this.cpuUser = this.getElement("cpu-user");
        this.cpuSystem = this.getElement("cpu-system");
        this.cpuNice = this.getElement("cpu-nice");
        this.cpuIdle = this.getElement("cpu-idle");
        this.cpuIowait = this.getElement("cpu-iowait");
        this.cpuIrq = this.getElement("cpu-irq");
        this.cpuSoftirq = this.getElement("cpu-softirq");
        this.cpuSteal = this.getElement("cpu-steal");

        this.memoryUsedPercent = this.getElement("memory-used-percent");
        this.memoryUsedBar = this.getElement("memory-used-bar");
        this.memoryTotal = this.getElement("memory-total");
        this.memoryUsed = this.getElement("memory-used");
        this.memoryFree = this.getElement("memory-free");
        this.memoryBuffCache = this.getElement("memory-buff-cache");
        this.memoryAvailable = this.getElement("memory-available");

        this.swapUsedPercent = this.getElement("swap-used-percent");
        this.swapUsedBar = this.getElement("swap-used-bar");
        this.swapTotal = this.getElement("swap-total");
        this.swapUsed = this.getElement("swap-used");
        this.swapFree = this.getElement("swap-free");

        this.processTableBody = this.getElement("process-table-body");
    }

    public start(): void {
        void this.update();

        this.timerId = window.setInterval(() => {
            void this.update();
        }, REFRESH_INTERVAL_MS);
    }

    public stop(): void {
        if (this.timerId === null)
            return;

        window.clearInterval(this.timerId);
        this.timerId = null;
    }

    private async update(): Promise<void> {
        try {
            const response = await fetch(API_URL, {
                cache: "no-store"
            });

            if (!response.ok)
                throw new Error(`HTTP ${response.status}`);

            const metrics = await response.json() as MetricsResponse;

            this.render(metrics);
            this.setConnectionStatus(true);
        } catch {
            this.setConnectionStatus(false);
        }
    }

    private render(metrics: MetricsResponse): void {
        this.renderGeneral(metrics.general);
        this.renderTasks(metrics.tasks);
        this.renderCpu(metrics.cpu);
        this.renderMemory(metrics.ram);
        this.renderSwap(metrics.swap);
        this.renderProcesses(metrics.processes);
    }

    private renderGeneral(general: GeneralInfo): void {
        this.generalTime.textContent = general.time;
        this.generalUptime.textContent = general.uptime;
        this.generalUsers.textContent = String(general.users);

        this.loadAverage1m.textContent = general.loadAverage[0].toFixed(2);
        this.loadAverage5m.textContent = general.loadAverage[1].toFixed(2);
        this.loadAverage15m.textContent = general.loadAverage[2].toFixed(2);
    }


    private renderTasks(tasks: TasksInfo): void {
        this.tasksTotal.textContent = String(tasks.total);
        this.tasksRunning.textContent = String(tasks.running);
        this.tasksSleeping.textContent = String(tasks.sleeping);
        this.tasksStopped.textContent = String(tasks.stopped);
        this.tasksZombie.textContent = String(tasks.zombie);
    }

    private renderCpu(cpu: CpuInfo): void {
        const usedPercent = this.clampPercent(100 - cpu.idle);

        this.cpuUsed.textContent = this.formatPercent(usedPercent);
        this.setProgress(this.cpuUsedBar, usedPercent);

        this.cpuUser.textContent = this.formatPercent(cpu.user);
        this.cpuSystem.textContent = this.formatPercent(cpu.system);
        this.cpuNice.textContent = this.formatPercent(cpu.nice);
        this.cpuIdle.textContent = this.formatPercent(cpu.idle);
        this.cpuIowait.textContent = this.formatPercent(cpu.iowait);
        this.cpuIrq.textContent = this.formatPercent(cpu.hi);
        this.cpuSoftirq.textContent = this.formatPercent(cpu.si);
        this.cpuSteal.textContent = this.formatPercent(cpu.steal);
    }

    private renderMemory(memory: MemoryInfo): void {
        const usedPercent = memory.total > 0
            ? this.clampPercent(memory.used / memory.total * 100)
            : 0;

        this.memoryUsedPercent.textContent = this.formatPercent(usedPercent);
        this.setProgress(this.memoryUsedBar, usedPercent);

        this.memoryTotal.textContent = this.formatMemory(memory.total);
        this.memoryUsed.textContent = this.formatMemory(memory.used);
        this.memoryFree.textContent = this.formatMemory(memory.free);
        this.memoryBuffCache.textContent = this.formatMemory(memory.buffCache);
        this.memoryAvailable.textContent = this.formatMemory(memory.available);
    }

    private renderSwap(swap: SwapInfo): void {
        const usedPercent = swap.total > 0
            ? this.clampPercent(swap.used / swap.total * 100)
            : 0;

        this.swapUsedPercent.textContent = this.formatPercent(usedPercent);
        this.setProgress(this.swapUsedBar, usedPercent);

        this.swapTotal.textContent = this.formatMemory(swap.total);
        this.swapUsed.textContent = this.formatMemory(swap.used);
        this.swapFree.textContent = this.formatMemory(swap.free);
    }

    private renderProcesses(processes: ProcessInfo[]): void {
        const fragment = document.createDocumentFragment();

        for (const process of processes) {
            const row = document.createElement("tr");

            row.append(
                this.createCell(String(process.pid)),
                this.createCell(process.user),
                this.createCell(process.priority),
                this.createCell(process.nice),
                this.createCell(this.formatProcessMemory(process.virtualMemory)),
                this.createCell(this.formatProcessMemory(process.residentMemory)),
                this.createCell(this.formatProcessMemory(process.sharedMemory)),
                this.createStateCell(process.state),
                this.createCell(this.formatPercent(process.cpuPercent)),
                this.createCell(this.formatPercent(process.memoryPercent)),
                this.createCell(process.time),
                this.createCommandCell(process.command)
            );

            fragment.append(row);
        }

        this.processTableBody.replaceChildren(fragment);
    }

    private createCell(value: string): HTMLTableCellElement {
        const cell = document.createElement("td");

        cell.textContent = value;
        cell.title = value;

        return cell;
    }

    private createCommandCell(value: string): HTMLTableCellElement {
        const cell = this.createCell(value);
        cell.classList.add("command-cell");

        return cell;
    }

    private createStateCell(state: string): HTMLTableCellElement {
        const cell = this.createCell(this.getStateLabel(state));
        cell.classList.add("state-cell");

        if (state === "R")
            cell.classList.add("state-running");
        else if (state === "S")
            cell.classList.add("state-sleeping");
        else if (state === "D")
            cell.classList.add("state-disk-sleep");
        else if (state === "I")
            cell.classList.add("state-idle");
        else if (state === "Z")
            cell.classList.add("state-zombie");
        else if (state === "T")
            cell.classList.add("state-stopped");
        else if (state === "t")
            cell.classList.add("state-traced");
        else
            cell.classList.add("state-other");

        return cell;
    }

    private getStateLabel(state: string): string {
        state.toUpperCase();
        switch (state) {
            case "R":
                return "Running";
            case "S":
                return "Sleeping";
            case "D":
                return "Unintr sleep";
            case "I":
                return "Idle";
            case "t":
                return "Traced";
            case "T":
                return "Stopped";
            case "Z":
                return "Zombie";
            default:
                return state;
        }
    }

    private setConnectionStatus(isConnected: boolean): void {
        this.connectionStatus.classList.toggle("ok", isConnected);
        this.connectionStatus.classList.toggle("error", !isConnected);
        this.connectionStatus.textContent = isConnected ? "ok" : "error";
    }

    private setProgress(element: HTMLElement, value: number): void {
        element.style.width = `${this.clampPercent(value)}%`;
    }

    private formatPercent(value: number): string {
        return `${value.toFixed(1)}%`;
    }

    private formatMemory(value: number): string {
        if (value >= 1024)
            return `${(value / 1024).toFixed(1)} GiB`;

        return `${value.toFixed(1)} MiB`;
    }


    private formatProcessMemory(value: number): string {
        if (value >= 1024 * 1024)
            return `${(value / 1024 / 1024).toFixed(1)}g`;

        if (value >= 1024)
            return `${(value / 1024).toFixed(1)}m`;

        return `${value}k`;
    }

    private clampPercent(value: number): number {
        return Math.max(0, Math.min(100, value));
    }

    private getElement(id: string): HTMLElement {
        const element = document.getElementById(id);

        if (element === null)
            throw new Error(`Element not found: ${id}`);

        return element;
    }
}

const dashboard = new Dashboard();

dashboard.start();

window.addEventListener("beforeunload", () => {
    dashboard.stop();
});