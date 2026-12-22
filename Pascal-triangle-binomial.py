#!/usr/bin/env python3

from fractions import Fraction
import math
import sys

_SP = None

SUPERSCRIPT_DIGITS = "⁰¹²³⁴⁵⁶⁷⁸⁹"
MENU_CHOICES = [
	"Afficher une ligne du triangle de Pascal",
	"Developper un binome (a + b)^n",
	"Quitter",
]


def _sp():
	global _SP
	if _SP is None:
		import sympy as sp
		_SP = sp
	return _SP


def _fraction_if_rational(expr):
	sp = _sp()
	if isinstance(expr, sp.Integer):
		return Fraction(int(expr), 1)
	if isinstance(expr, sp.Rational):
		return Fraction(int(expr.p), int(expr.q))
	return expr


def fmt_val(val):
	if isinstance(val, Fraction):
		return str(val.numerator) if val.denominator == 1 else f"{val.numerator}/{val.denominator}"
	return str(val)


def info(message):
	print(message)


def fail(message, code=1):
	print(f"✗ {message}", file=sys.stderr)
	sys.exit(code)


def int_to_superscript(n):
	if not isinstance(n, int):
		fail(f"Expected int, got {type(n).__name__}.")
	sign = "⁻" if n < 0 else ""
	digits = "".join(SUPERSCRIPT_DIGITS[int(d)] for d in str(abs(n)))
	return sign + digits


def k_parmi_n(n, k):
	"""Logique inspiree de k_choose_n_factored_base, sans dependance matricielle."""
	if isinstance(k, bool) or not isinstance(k, int):
		fail("k must be an integer.")
	if k < 0:
		return Fraction(0, 1)
	if k == 0:
		return Fraction(1, 1)
	if isinstance(n, bool):
		fail("n cannot be a boolean.")
	if isinstance(n, int):
		if n < 0 or k > n:
			fail("n and k must satisfy 0 <= k <= n.")
		# Utile : math.comb gère directement la symétrie et la réduction en C.
		return Fraction(math.comb(n, k), 1)
	if isinstance(n, Fraction):
		prod_num = Fraction(1, 1)
		for i in range(k):
			prod_num *= n - Fraction(i, 1)
		return prod_num / Fraction(math.factorial(k), 1)
	sp = _sp()
	n_sym = sp.sympify(n)
	prod_num = sp.Integer(1)
	for i in range(k):
		prod_num *= n_sym - i
	expr = sp.Mul(sp.Rational(1, math.factorial(k)), prod_num, evaluate=False)
	return _fraction_if_rational(sp.factor(expr))


def coef_binomial(n, k):
	val = k_parmi_n(n, k)
	if isinstance(val, Fraction) and val.denominator == 1:
		return int(val.numerator)
	return val


def pascal_row_ints(n):
	if n < 0:
		fail("Row number must be a non-negative integer.")
	# Utile : calcul jusqu'à n//2 puis miroir pour éviter la moitié des appels.
	half = [math.comb(n, k) for k in range(n // 2 + 1)]
	mirror = half if n % 2 == 1 else half[:-1]
	return half + mirror[::-1]


def display_pascal_row(n):
	row = pascal_row_ints(n)
	headers = [f"k={k}" for k in range(n + 1)]
	values = [fmt_val(Fraction(v, 1)) for v in row]
	widths = [max(len(h), len(v)) for h, v in zip(headers, values)]
	sep = "+" + "+".join("-" * (w + 2) for w in widths) + "+"
	hdr = "|" + "|".join(f" {h.center(w)} " for h, w in zip(headers, widths)) + "|"
	val = "|" + "|".join(f" {v.center(w)} " for v, w in zip(values, widths)) + "|"
	print(sep)
	print(hdr)
	print(sep)
	print(val)
	print(sep)


def parse_monomial(expr):
	"""Parse un monome simple comme 'x', '-y', '2a', '1/2x', '-3/4', '3' -> (Fraction, var) ou None."""
	s = expr.strip().replace(" ", "")
	if not s:
		return None
	sign = 1
	if s.startswith("+"):
		s = s[1:]
	elif s.startswith("-"):
		sign = -1
		s = s[1:]
	if not s:
		return None
	if s.isalpha():
		return Fraction(sign), s
	try:
		return sign * Fraction(s), ""
	except ValueError:
		pass
	if "*" in s:
		left, right = s.split("*", 1)
		if right.isalpha():
			try:
				return sign * Fraction(left), right
			except ValueError:
				return None
		return None
	i = 0
	while i < len(s) and (s[i].isdigit() or s[i] == "/"):
		i += 1
	coeff_str = s[:i]
	var = s[i:]
	if not var.isalpha():
		return None
	try:
		coeff = Fraction(coeff_str) if coeff_str else Fraction(1)
	except ValueError:
		return None
	return sign * coeff, var


def format_term_unicode(coeff, parts):
	if coeff == 0:
		return "0"
	merged = {}
	for var, exp in parts:
		if exp == 0:
			continue
		merged[var] = merged.get(var, 0) + exp
	var_str = ""
	for var, exp in sorted(merged.items()):
		var_str += var if exp == 1 else f"{var}{int_to_superscript(exp)}"
	abs_c = abs(coeff)
	if not var_str:
		body = fmt_val(abs_c)
	elif abs_c == 1:
		body = var_str
	elif isinstance(abs_c, Fraction) and abs_c.denominator != 1:
		body = f"({fmt_val(abs_c)})·{var_str}"
	else:
		body = f"{fmt_val(abs_c)}·{var_str}"
	return f"-{body}" if coeff < 0 else body


def format_term_latex(coeff, parts):
	if coeff == 0:
		return "0"
	merged = {}
	for var, exp in parts:
		if exp == 0:
			continue
		merged[var] = merged.get(var, 0) + exp
	var_str = "".join(
		var if exp == 1 else f"{var}^{{{exp}}}"
		for var, exp in sorted(merged.items())
	)
	abs_c = abs(coeff)
	if not var_str:
		if isinstance(abs_c, Fraction) and abs_c.denominator != 1:
			body = f"\\frac{{{abs_c.numerator}}}{{{abs_c.denominator}}}"
		else:
			body = fmt_val(abs_c)
	elif abs_c == 1:
		body = var_str
	elif isinstance(abs_c, Fraction) and abs_c.denominator != 1:
		body = f"\\frac{{{abs_c.numerator}}}{{{abs_c.denominator}}}{var_str}"
	else:
		body = f"{fmt_val(abs_c)}{var_str}"
	return f"-{body}" if coeff < 0 else body


def join_terms(terms):
	out = ""
	for idx, t in enumerate(terms):
		if t.startswith("-"):
			body = t[1:]
			out += f"-{body}" if idx == 0 else f" - {body}"
		else:
			out += t if idx == 0 else f" + {t}"
	return out


def expand_with_sympy(a_input, b_input, n, use_latex=False):
	sp = _sp()
	try:
		expr = sp.expand((sp.sympify(a_input) + sp.sympify(b_input)) ** n)
	except Exception as exc:
		fail(f"Invalid symbolic expression: {exc}")
	info(f"({a_input.strip()} + {b_input.strip()}){int_to_superscript(n)} = {expr}")
	if use_latex:
		print(f"[LaTeX] {sp.latex(expr)}")


def expand_binomial(a_input, b_input, n, use_latex=False):
	if n < 0:
		fail("n must be a non-negative integer.")
	parsed_a = parse_monomial(a_input)
	parsed_b = parse_monomial(b_input)
	if parsed_a is None or parsed_b is None:
		expand_with_sympy(a_input, b_input, n, use_latex=use_latex)
		return
	ca, va = parsed_a
	cb, vb = parsed_b
	if not va and not vb:
		val = (ca + cb) ** n
		info(f"({fmt_val(ca)} + {fmt_val(cb)}){int_to_superscript(n)} = {fmt_val(val)}")
		if use_latex:
			print(f"[LaTeX] ({fmt_val(ca)} + {fmt_val(cb)})^{{{n}}} = {fmt_val(val)}")
		return

	# Utile : pré-calculer les puissances évite de recalculer ca**(n-k) et cb**k à chaque tour.
	pow_a = [Fraction(1, 1)] * (n + 1)
	pow_b = [Fraction(1, 1)] * (n + 1)
	for i in range(1, n + 1):
		pow_a[i] = pow_a[i - 1] * ca
		pow_b[i] = pow_b[i - 1] * cb

	base_unicode = f"({a_input.strip()} + {b_input.strip()}){int_to_superscript(n)}"
	terms_unicode = []
	combined = {}
	for k in range(n + 1):
		c = Fraction(math.comb(n, k), 1)
		coeff = c * pow_a[n - k] * pow_b[k]
		parts = []
		if va:
			parts.append((va, n - k))
		if vb:
			parts.append((vb, k))
		terms_unicode.append(format_term_unicode(coeff, parts))
		key = tuple(sorted((var, exp) for var, exp in parts if exp != 0))
		combined[key] = combined.get(key, Fraction(0, 1)) + coeff
	info(f"{base_unicode} = {join_terms(terms_unicode)}")
	reduced_items = [(key, coeff) for key, coeff in combined.items() if coeff != 0]
	reduced_unicode = [
		format_term_unicode(coeff, list(key))
		for key, coeff in reduced_items
	] or ["0"]
	info(f"{' ' * len(base_unicode)} = {join_terms(reduced_unicode)}")
	if use_latex:
		reduced_latex = [
			format_term_latex(coeff, list(key))
			for key, coeff in reduced_items
		] or ["0"]
		print(f"[LaTeX] {join_terms(reduced_latex)}")


def prompt_int(label):
	raw = input(label).strip()
	if not raw:
		fail("No value entered.")
	try:
		return int(raw)
	except ValueError:
		fail(f"'{raw}' is not a valid integer.")


def run_triangle_interactive():
	n = prompt_int("Numero de la ligne : ")
	print()
	display_pascal_row(n)


def run_binomial_interactive():
	a_input = input("Valeur ou symbole pour a [a] : ").strip() or "a"
	b_input = input("Valeur ou symbole pour b [b] : ").strip() or "b"
	n = prompt_int("Valeur de n : ")
	ans = input("Aussi afficher en LaTeX ? [o/N] : ").strip().lower()
	use_latex = ans in ("o", "oui", "y", "yes")
	print()
	expand_binomial(a_input, b_input, n, use_latex=use_latex)


def main():
	for idx, label in enumerate(MENU_CHOICES, start=1):
		print(f"  {idx}. {label}")
	choice = input("Que voulez-vous faire ? ").strip()
	print()

	if choice in ("3", "q", "quitter"):
		info("A bientot !")
		return
	if choice == "1":
		run_triangle_interactive()
		return
	if choice == "2":
		run_binomial_interactive()
		return
	fail(f"Invalid choice: '{choice}'.")


if __name__ == "__main__":
	main()
