#!/usr/bin/env python3

import argparse
import random
import shutil
import sys
import time
from abc import ABC, abstractmethod
from dataclasses import dataclass

import questionary
from rich.align import Align
from rich.console import Console
from rich.live import Live
from rich.markdown import Markdown
from rich.panel import Panel
from rich.progress import (
	BarColumn,
	MofNCompleteColumn,
	Progress,
	SpinnerColumn,
	TaskID,
	TextColumn,
	TimeElapsedColumn,
)
from rich.rule import Rule
from rich.syntax import Syntax
from rich.table import Table
from rich.text import Text
from rich.tree import Tree

console = Console()
VERSION = "2.1.4"

MENU_STYLE = questionary.Style(
	[
		("qmark", "fg:cyan bold"),
		("question", "bold"),
		("pointer", "fg:cyan bold"),
		("highlighted", "fg:cyan"),
		("selected", "fg:cyan bold"),
		("answer", "fg:green bold"),
	]
)

TABLE_DATA: list[tuple[str, bool, int, str]] = [
	("Alice", True, 98, "0.42s"),
	("Bob", False, 34, "1.21s"),
	("Carla", True, 87, "0.67s"),
	("David", True, 91, "0.38s"),
	("Emma", False, 52, "0.99s"),
]

SAMPLE_CODE = (
	"def fibonacci(n: int) -> int:\n"
	"    # Return the n-th Fibonacci number.\n"
	"    a, b = 0, 1\n"
	"    for _ in range(n):\n"
	"        a, b = b, a + b\n"
	"    return a\n"
)

SAMPLE_MARKDOWN = (
	"# Project Report\n\n"
	"## Summary\n"
	"- **Status**: On track\n"
	"- **Coverage**: 92%\n"
	"- *Next milestone*: v2.0\n\n"
	"```python\n"
	'print("hello world")\n'
	"```\n"
)

LOG_LEVELS: list[tuple[str, str]] = [
	("INFO", "cyan"),
	("DEBUG", "white"),
	("WARNING", "yellow"),
	("ERROR", "red"),
]

LOG_MESSAGES: list[str] = [
	"Connecting to database...",
	"Cache warmed up successfully",
	"Received request GET /api/users",
	"Slow query detected (312ms)",
	"Retrying failed connection",
	"Background job finished",
	"Memory usage at 74%",
	"New client connected",
]


class Demo(ABC):
	slug: str
	label: str

	@abstractmethod
	def run(self) -> None:
		raise NotImplementedError


class SimpleBarDemo(Demo):
	slug = "simple-loading-bar"
	label = "Simple loading bar"

	def run(self) -> None:
		console.print(Rule("[bold yellow]Simple loading bar"))
		console.print()
		with Progress(
			TextColumn("[bold blue]{task.description}"),
			BarColumn(bar_width=40),
			"[progress.percentage]{task.percentage:>3.0f}%",
			TimeElapsedColumn(),
			console=console,
		) as progress:
			task: TaskID = progress.add_task("Loading...", total=100)
			while not progress.finished:
				progress.advance(task, random.randint(1, 4))
				time.sleep(0.04)
		console.print("[green]✓ Done![/]")
		time.sleep(0.5)


class MultiBarsDemo(Demo):
	slug = "multiple-bars-in-parallel"
	label = "Multiple bars in parallel"

	def run(self) -> None:
		console.print(Rule("[bold yellow]Multiple bars in parallel"))
		console.print()
		with Progress(
			SpinnerColumn(),
			TextColumn("[bold]{task.description:<20}"),
			BarColumn(bar_width=30),
			MofNCompleteColumn(),
			TimeElapsedColumn(),
			console=console,
		) as progress:
			t1 = progress.add_task("[red]Download", total=60)
			t2 = progress.add_task("[green]Processing", total=40)
			t3 = progress.add_task("[blue]Saving", total=20)
			while not progress.finished:
				progress.advance(t1, random.randint(0, 3))
				progress.advance(t2, random.randint(0, 2))
				progress.advance(t3, random.randint(0, 1))
				time.sleep(0.06)
		console.print("[green]✓ All tasks completed![/]")
		time.sleep(0.5)


class TableDemo(Demo):
	slug = "formatted-table"
	label = "Formatted table"

	def run(self) -> None:
		console.print(Rule("[bold yellow]Formatted table"))
		console.print()
		table = Table(
			title="Test results",
			show_header=True,
			header_style="bold magenta",
			border_style="bright_black",
			show_lines=True,
		)
		table.add_column("Name", style="cyan", no_wrap=True)
		table.add_column("Status", justify="center")
		table.add_column("Score", justify="right")
		table.add_column("Time", justify="right", style="dim")
		for name, ok, score, elapsed in TABLE_DATA:
			status = "[green]✓ OK[/]" if ok else "[red]✗ FAIL[/]"
			score_str = f"[white]{score}[/]" if ok else f"[red]{score}[/]"
			table.add_row(name, status, score_str, elapsed)
		console.print(table)
		console.print()
		time.sleep(0.5)


class DashboardDemo(Demo):
	slug = "real-time-dashboard"
	label = "Real-time dashboard"

	def run(self) -> None:
		console.print(Rule("[bold yellow]Real-time dashboard"))
		console.print("[dim]Updated every 0.5s — Ctrl+C to stop[/]\n")
		time.sleep(0.5)
		try:
			with Live(console=console, refresh_per_second=2) as live:
				for _ in range(12):
					panel = Panel(
						Align.center(make_stats_table()),
						title="[bold cyan]System Monitor[/]",
						title_align="center",
						border_style="cyan",
						padding=(1, 2),
					)
					live.update(panel)
					time.sleep(0.5)
		except KeyboardInterrupt:
			console.print("\n[dim]Stopped by user.[/]")
		console.print("[green]✓ Dashboard closed.[/]")
		time.sleep(0.3)


class TreeDemo(Demo):
	slug = "tree-view"
	label = "Tree view"

	def run(self) -> None:
		console.print(Rule("[bold yellow]Tree view"))
		console.print()
		tree = Tree("[bold cyan]myapp/")
		src = tree.add("[bold]src/")
		src.add("main.py")
		src.add("interface.py")
		utils = src.add("[bold]utils/")
		utils.add("helpers.py")
		utils.add("logger.py")
		tests = tree.add("[bold]tests/")
		tests.add("test_main.py")
		tree.add("README.md")
		tree.add("requirements.txt")
		console.print(tree)
		console.print()
		console.print("[green]✓ Tree rendered![/]")
		time.sleep(0.5)


class SyntaxDemo(Demo):
	slug = "syntax-highlighting"
	label = "Syntax highlighting"

	def run(self) -> None:
		console.print(Rule("[bold yellow]Syntax highlighting"))
		console.print()
		syntax = Syntax(SAMPLE_CODE, "python", theme="monokai", line_numbers=True)
		console.print(Panel(syntax, border_style="bright_black", title="fibonacci.py"))
		console.print()
		time.sleep(0.5)


class MarkdownDemo(Demo):
	slug = "markdown-rendering"
	label = "Markdown rendering"

	def run(self) -> None:
		console.print(Rule("[bold yellow]Markdown rendering"))
		console.print()
		console.print(Markdown(SAMPLE_MARKDOWN))
		console.print()
		time.sleep(0.5)


class FormDemo(Demo):
	slug = "interactive-form"
	label = "Interactive form"

	def run(self) -> None:
		console.print(Rule("[bold yellow]Interactive form"))
		console.print()
		name = questionary.text(
			"What is your name?",
			qmark="[?]",
			style=MENU_STYLE,
		).ask()
		if name is None:
			return
		language = questionary.select(
			"Favorite programming language?",
			choices=[
				questionary.Choice(title=" Python", value="Python"),
				questionary.Choice(title=" JavaScript", value="JavaScript"),
				questionary.Choice(title=" Rust", value="Rust"),
				questionary.Choice(title=" Go", value="Go"),
			],
			qmark="[?]",
			pointer=" [»]",
			style=MENU_STYLE,
		).ask()
		if language is None:
			return
		features = questionary.checkbox(
			"Which features interest you?",
			choices=[
				questionary.Choice(title=" Type hints", value="Type hints"),
				questionary.Choice(title=" Async", value="Async"),
				questionary.Choice(title=" Testing", value="Testing"),
				questionary.Choice(title=" CLI tools", value="CLI tools"),
			],
			qmark="[?]",
			pointer=" [»]",
			style=MENU_STYLE,
		).ask()
		if features is None:
			return
		confirmed = questionary.confirm(
			"Submit the form?",
			qmark="[?]",
			style=MENU_STYLE,
		).ask()
		if confirmed is None:
			return
		console.print()
		if confirmed:
			summary = Table(box=None, show_header=False, padding=(0, 2))
			summary.add_column("Field", style="cyan")
			summary.add_column("Value", style="bold white")
			summary.add_row("Name", str(name))
			summary.add_row("Language", str(language))
			summary.add_row("Features", ", ".join(features) if features else "-")
			console.print(
				Panel(
					Align.center(summary),
					title="[bold green]Form submitted[/]",
					title_align="center",
					border_style="green",
				)
			)
		else:
			console.print("[yellow]Form cancelled.[/]")
		time.sleep(0.5)


class LogStreamDemo(Demo):
	slug = "log-stream-simulation"
	label = "Log stream simulation"

	def run(self) -> None:
		console.print(Rule("[bold yellow]Log stream simulation"))
		console.print("[dim]Simulating 15 log lines...[/]\n")
		for _ in range(15):
			level, color = random.choice(LOG_LEVELS)
			message = random.choice(LOG_MESSAGES)
			timestamp = time.strftime("%H:%M:%S")
			line = Text()
			line.append(f"[{timestamp}] ", style="dim")
			line.append(f"{level:<8}", style=color)
			line.append(message)
			console.print(line)
			time.sleep(0.15)
		console.print("[green]✓ Log stream ended.[/]")
		time.sleep(0.5)


@dataclass(frozen=True)
class DemoCatalog:
	demos: tuple[Demo, ...]

	@property
	def by_label(self) -> dict[str, Demo]:
		return {demo.label: demo for demo in self.demos}

	@property
	def by_slug(self) -> dict[str, Demo]:
		mapping: dict[str, Demo] = {}
		for demo in self.demos:
			if demo.slug in mapping:
				raise ValueError(f"Duplicate demo slug detected: {demo.slug!r}")
			mapping[demo.slug] = demo
		return mapping


CATALOG = DemoCatalog(
	demos=(
		SimpleBarDemo(),
		MultiBarsDemo(),
		TableDemo(),
		DashboardDemo(),
		TreeDemo(),
		SyntaxDemo(),
		MarkdownDemo(),
		FormDemo(),
		LogStreamDemo(),
	)
)


def make_stats_table() -> Table:
	t = Table(box=None, show_header=False, padding=(0, 2))
	t.add_column("Key", style="cyan")
	t.add_column("Value", style="bold white")
	cpu = random.randint(10, 95)
	ram = random.randint(30, 85)
	disk = random.randint(40, 70)
	uptime_h = random.randint(1, 9)
	uptime_m = random.randint(10, 59)
	t.add_row("CPU", f"{'█' * (cpu // 10)}{'░' * (10 - cpu // 10)} {cpu}%")
	t.add_row("RAM", f"{'█' * (ram // 10)}{'░' * (10 - ram // 10)} {ram}%")
	t.add_row("Disk", f"{'█' * (disk // 10)}{'░' * (10 - disk // 10)} {disk}%")
	t.add_row("Uptime", f"{uptime_h}h {uptime_m}m")
	return t


def build_parser(catalog: DemoCatalog) -> argparse.ArgumentParser:
	by_slug = catalog.by_slug
	width = max((len(slug) for slug in by_slug), default=0) + 2
	demo_list = "\n".join(f"  {slug:<{width}} {demo.label}" for slug, demo in by_slug.items())
	parser = argparse.ArgumentParser(
		description="Interactive terminal UI demo built with Rich & Questionary.",
		epilog=f"Demos disponibles pour -d/--demo :\n{demo_list}",
		formatter_class=argparse.RawDescriptionHelpFormatter,
	)
	parser.add_argument("-v", "--version", action="version", version=f"%(prog)s {VERSION}")
	parser.add_argument("-d", "--demo", choices=list(by_slug.keys()), metavar="DEMO")
	parser.add_argument("-ld", "--list-demos", action="store_true")
	return parser


def splash_screen() -> None:
	console.clear()
	console.print()
	body = Align.center(
		f"[bold cyan]MyApp Console v{VERSION}[/]\n[dim]Python interface with Rich & Questionary[/]"
	)
	console.print(
		Panel(
			body,
			title="[bold white]Accueil[/]",
			title_align="center",
			border_style="cyan",
			padding=(1, 8),
		)
	)
	console.print()


def pause_return() -> None:
	if not sys.stdin.isatty():
		return
	try:
		input("\n  [ Press Enter to return to the menu... ]")
	except (KeyboardInterrupt, EOFError):
		pass


def run_menu(catalog: DemoCatalog) -> None:
	by_label = catalog.by_label
	labels = list(by_label.keys())
	while True:
		splash_screen()
		width = max(20, shutil.get_terminal_size((80, 24)).columns - 6)
		sep = questionary.Separator("─" * width)
		choices = [questionary.Choice(title=f" {label}", value=label) for label in labels]
		choices.extend([sep, questionary.Choice(title=" Quit", value="Quit")])
		try:
			choice = questionary.select(
				"What would you like to see?",
				choices=choices,
				qmark="[?]",
				pointer=" [»]",
				style=MENU_STYLE,
			).ask()
		except KeyboardInterrupt:
			console.print("\n[yellow]Goodbye![/]")
			break
		if choice in (None, "Quit"):
			console.print("[yellow]Goodbye![/]")
			break
		console.print()
		demo = by_label.get(choice)
		if demo is not None:
			demo.run()
		pause_return()


def main(argv: list[str] | None = None) -> int:
	parser = build_parser(CATALOG)
	args = parser.parse_args(argv)
	by_slug = CATALOG.by_slug

	if args.list_demos:
		for slug, demo in by_slug.items():
			console.print(f"{demo.label}")
		return 0

	if args.demo is not None:
		splash_screen()
		by_slug[args.demo].run()
		return 0

	run_menu(CATALOG)
	return 0


if __name__ == "__main__":
	raise SystemExit(main())
