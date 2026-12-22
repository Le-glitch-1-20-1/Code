#!/usr/bin/env python3

import math
import sys
from fractions import Fraction

def log_info(msg):
	print(f"\n[INFO] {msg}")

def log_warning(msg):
	print(f"\n[WARNING] {msg}", file=sys.stderr)

def log_debug(msg):
	print(f"\n[DEBUG] {msg}", file=sys.stderr)

def log_error(msg):
	print(f"\n[ERROR] {msg}", file=sys.stderr)

_SP = None

def _sp():
	global _SP
	if _SP is None:
		import sympy as sp
		_SP = sp
	return _SP

def _is_complex_tuple(val):
	return isinstance(val, tuple) and len(val) == 2

def _validate_real_float(x):
	# math.isfinite (en C) remplace x != x ou abs(x) == inf
	if not math.isfinite(x):
		raise ValueError("NaN and infinite values are not allowed.")

def _fraction_if_rational(expr):
	sp = _sp()
	if isinstance(expr, sp.Integer):
		return Fraction(int(expr), 1)
	if isinstance(expr, sp.Rational):
		return Fraction(int(expr.p), int(expr.q))
	return expr

def _strict_positive_int(val, msg):
	if isinstance(val, bool) or not isinstance(val, int) or val <= 0:
		raise ValueError(msg)
	return val

def _expr_to_exact(expr):
	sp = _sp()
	if expr.has(sp.nan, sp.oo, -sp.oo, sp.zoo):
		raise ValueError("NaN and infinite values are not allowed.")
	return _fraction_if_rational(expr)

def _is_sympy(val):
	return _SP is not None and isinstance(val, _SP.Basic)

def to_exact_val(val):
	if isinstance(val, bool):
		raise ValueError("Booleans are not allowed.")
	if isinstance(val, Fraction):
		return val
	if isinstance(val, int):
		return Fraction(val, 1)
	if isinstance(val, float):
		_validate_real_float(val)
		return Fraction(str(val))
	if isinstance(val, complex):
		_validate_real_float(val.real)
		_validate_real_float(val.imag)
		sp = _sp()
		re = sp.Rational(Fraction(str(val.real)))
		im = sp.Rational(Fraction(str(val.imag)))
		return _expr_to_exact(re + sp.I * im)
	if _is_complex_tuple(val):
		sp = _sp()
		return _expr_to_exact(to_sympy(val[0]) + sp.I * to_sympy(val[1]))
	if _is_sympy(val):
		return _expr_to_exact(val)
	if isinstance(val, str):
		text = val.strip()
		if not text:
			raise ValueError("Empty string not allowed.")
		try:
			return Fraction(text)
		except ValueError:
			pass
		sp = _sp()
		try:
			expr = sp.sympify(text, locals={"i": sp.I})
		except Exception as exc:
			raise ValueError(f"Invalid value: {val!r}") from exc
		return _expr_to_exact(expr)
	raise TypeError(f"Unsupported type: {type(val).__name__}")

def to_sympy(val):
	v = val if isinstance(val, Fraction) else to_exact_val(val)
	if isinstance(v, Fraction):
		return _sp().Rational(v.numerator, v.denominator)
	return v

def _is_zero_norm(v):
	if isinstance(v, Fraction):
		return v == 0
	return bool(_sp().simplify(v) == 0)

def _is_zero(val):
	return _is_zero_norm(val if isinstance(val, Fraction) else to_exact_val(val))

def _pivot_key(val):
	v = val if isinstance(val, Fraction) else to_exact_val(val)
	if _is_zero_norm(v):
		return (-1, 0.0)
	if isinstance(v, Fraction):
		return (2, float(abs(v)))
	sp = _sp()
	if v.is_number and not v.has(sp.Symbol):
		try:
			return (2, float(sp.Abs(v).evalf()))
		except Exception:
			pass
	return (1, -float(sp.count_ops(v)))

def _scalar_op(a, b, f_op, sp_op, division=False):
	# Fast-path sans re-validation si a et b sont déjà des Fraction
	if isinstance(a, Fraction) and isinstance(b, Fraction):
		if division and b == 0:
			raise ZeroDivisionError("Division by zero.")
		return f_op(a, b)
	va = a if isinstance(a, Fraction) else to_exact_val(a)
	vb = b if isinstance(b, Fraction) else to_exact_val(b)
	if isinstance(va, Fraction) and isinstance(vb, Fraction):
		if division and vb == 0:
			raise ZeroDivisionError("Division by zero.")
		return f_op(va, vb)
	sp = _sp()
	sa, sb = to_sympy(va), to_sympy(vb)
	if division and _is_zero_norm(sb):
		raise ZeroDivisionError("Division by zero.")
	return _fraction_if_rational(sp.simplify(sp_op(sa, sb)))

def _c_add(a, b):
	if isinstance(a, Fraction) and isinstance(b, Fraction):
		return a + b
	return _scalar_op(a, b, lambda x, y: x + y, lambda x, y: x + y)

def _c_sub(a, b):
	if isinstance(a, Fraction) and isinstance(b, Fraction):
		return a - b
	return _scalar_op(a, b, lambda x, y: x - y, lambda x, y: x - y)

def _c_mult(a, b):
	if isinstance(a, Fraction) and isinstance(b, Fraction):
		return a * b
	return _scalar_op(a, b, lambda x, y: x * y, lambda x, y: x * y)

def _c_div(a, b):
	if isinstance(a, Fraction) and isinstance(b, Fraction):
		if b == 0:
			raise ZeroDivisionError("Division by zero.")
		return a / b
	return _scalar_op(a, b, lambda x, y: x / y, lambda x, y: x / y, division=True)

def fmt_val(val):
	v = val if isinstance(val, Fraction) else to_exact_val(val)
	if isinstance(v, Fraction):
		return str(v.numerator) if v.denominator == 1 else f"{v.numerator}/{v.denominator}"
	return str(v).replace("**", "^").replace("*", "") if v.is_Atom else str(v)

def validate_scalar(val, name="scalar", allow_zero=True):
	v = to_exact_val(val)
	if not allow_zero and _is_zero_norm(v):
		raise ZeroDivisionError(f"The parameter '{name}' cannot be zero.")
	return v

def _matrix(l, c, fill):
	return [[fill(i, j) for j in range(c)] for i in range(l)]

def _dimensions(mat):
	return len(mat), len(mat[0])

def validate_matrix_2d(M, name="M"):
	if _is_sympy(M) and hasattr(M, "rows") and hasattr(M, "cols"):
		if M.rows == 0 or M.cols == 0:
			raise ValueError(f"'{name}' must be a non-empty 2D matrix.")
		return _matrix(M.rows, M.cols, lambda i, j: to_exact_val(M[i, j]))
	if not isinstance(M, (list, tuple)) or len(M) == 0:
		raise ValueError(f"'{name}' must be a non-empty 2D matrix.")
	nb_cols = len(M[0])
	if not all(isinstance(row, (list, tuple)) and len(row) == nb_cols and nb_cols > 0 for row in M):
		raise ValueError(f"'{name}' must be a non-empty rectangular 2D matrix.")
	return _matrix(len(M), nb_cols, lambda i, j: to_exact_val(M[i][j]))

def validate_square_matrix(M, name="M"):
	mat = validate_matrix_2d(M, name=name)
	l, c = _dimensions(mat)
	if l != c:
		raise ValueError(f"'{name}' must be a square matrix (got {(l, c)}).")
	return mat

def identity(n):
	_strict_positive_int(n, "The identity matrix size must be a strictly positive integer.")
	return [
		[Fraction(1, 1) if i == j else Fraction(0, 1) for j in range(n)]
		for i in range(n)
	]

def _elementwise_op(A, B, op, op_name):
	mat_A = validate_matrix_2d(A, "A")
	mat_B = validate_matrix_2d(B, "B")
	dim_A, dim_B = _dimensions(mat_A), _dimensions(mat_B)
	if dim_A != dim_B:
		raise ValueError(f"Incompatible dimensions for {op_name} : {dim_A} and {dim_B}.")
	l, c = dim_A
	return [[op(mat_A[i][j], mat_B[i][j]) for j in range(c)] for i in range(l)]

def add(A, B):
	return _elementwise_op(A, B, _c_add, "addition")

def sub(A, B):
	return _elementwise_op(A, B, _c_sub, "subtraction")

def mult(A, B=None, scalar=None):
	mat_A = validate_matrix_2d(A, "A")
	if B is None and scalar is None:
		raise ValueError("You must provide a matrix 'B' or a 'scalar'.")
	factor = Fraction(1, 1) if scalar is None else validate_scalar(scalar, "scalar")
	l, c = _dimensions(mat_A)
	if B is None:
		return [[_c_mult(mat_A[i][j], factor) for j in range(c)] for i in range(l)]
	mat_B = validate_matrix_2d(B, "B")
	n, m = _dimensions(mat_B)
	if c != n:
		raise ValueError(f"Incompatible dimensions for matrix multiplication: {(l, c)} and {(n, m)}.")

	# Transposition locale pour un meilleur accès mémoire cache
	mat_BT = list(zip(*mat_B))
	out = []
	for i in range(l):
		row_A = mat_A[i]
		row_out = []
		for j in range(m):
			col_B = mat_BT[j]
			if all(isinstance(x, Fraction) for x in row_A) and all(isinstance(y, Fraction) for y in col_B) and isinstance(factor, Fraction):
				# math.fsum est pour float ; pour Fraction, somme directe en C-level loop
				total_sum = sum((row_A[k] * col_B[k] for k in range(c)), Fraction(0, 1))
				row_out.append(total_sum * factor)
			else:
				total_sum = Fraction(0, 1)
				for k in range(c):
					total_sum = _c_add(total_sum, _c_mult(row_A[k], col_B[k]))
				row_out.append(_c_mult(total_sum, factor))
		out.append(row_out)
	return out

def power(M, n):
	if isinstance(n, bool) or not isinstance(n, int):
		raise ValueError("The exponent must be an integer.")
	mat = validate_square_matrix(M, "M")
	size, _ = _dimensions(mat)
	result = identity(size)
	if n == 0:
		return result
	base = inverse(mat) if n < 0 else mat
	exp = abs(n)
	while exp > 0:
		if exp & 1:
			result = mult(result, base)
		exp >>= 1
		if exp > 0:
			base = mult(base, base)
	return result

def div(A, B=None, scalar=None):
	mat_A = validate_matrix_2d(A, "A")
	if scalar is not None and B is not None:
		raise ValueError("Specify either 'B' (matrix) or 'scalar', not both.")
	if scalar is not None:
		s = validate_scalar(scalar, "scalar", allow_zero=False)
		l, c = _dimensions(mat_A)
		return [[_c_div(mat_A[i][j], s) for j in range(c)] for i in range(l)]
	if B is None:
		raise ValueError("You must provide a matrix 'B' or a 'scalar'.")
	mat_B = validate_square_matrix(B, "B")
	_, c_A = _dimensions(mat_A)
	n_B, _ = _dimensions(mat_B)
	if c_A != n_B:
		raise ValueError(f"Incompatible dimensions for matrix division: {_dimensions(mat_A)} and {(n_B, n_B)}.")
	return mult(mat_A, inverse(mat_B))

def display_matrix(title, M, sep=None):
	if isinstance(M, (int, float, complex, Fraction)) or _is_complex_tuple(M) or _is_sympy(M):
		log_info(f"\n{title} : {fmt_val(M)}")
		return
	arr = validate_matrix_2d(M, title)
	l, c = _dimensions(arr)
	cells = [[fmt_val(x) for x in row] for row in arr]
	widths = [max(len(cells[i][j]) for i in range(l)) for j in range(c)]
	print(f"\n[{title}]")
	for row in cells:
		parts = []
		for j, val in enumerate(row):
			if sep is not None and j == sep:
				parts.append("|")
			parts.append(val.rjust(widths[j]))
		print(f"[ {'  '.join(parts)} ]")
	print()

def submatrix(m, row, col):
	mat = validate_matrix_2d(m, "m")
	l, c = _dimensions(mat)
	if l <= 2 or c <= 2:
		raise ValueError("submatrix must only be called on a matrix of at least 3x3 to produce at least a 2x2.")
	if not (0 <= row < l) or not (0 <= col < c):
		raise IndexError(f"Indices ({row}, {col}) out of range for a matrix of size {(l, c)}.")
	return [[mat[i][j] for j in range(c) if j != col] for i in range(l) if i != row]

def _check_max_dim(n, max_dim):
	if max_dim is not None and n > max_dim:
		raise ValueError(f"Dimension {n} above the limit ({max_dim}).")

def det(M, max_dim=None):
	mat = validate_square_matrix(M, "M")
	n, _ = _dimensions(mat)
	_check_max_dim(n, max_dim)
	if n == 1:
		return mat[0][0]
	if n == 2:
		return _c_sub(_c_mult(mat[0][0], mat[1][1]), _c_mult(mat[1][0], mat[0][1]))

	# Élimination de Gauss en O(n^3) pour les matrices purement Fraction
	if all(isinstance(mat[i][j], Fraction) for i in range(n) for j in range(n)):
		B = [list(row) for row in mat]
		sign = 1
		for col in range(n):
			pivot_row = max(range(col, n), key=lambda r: abs(B[r][col]))
			if B[pivot_row][col] == 0:
				return Fraction(0, 1)
			if pivot_row != col:
				B[col], B[pivot_row] = B[pivot_row], B[col]
				sign = -sign
			pivot = B[col][col]
			for i in range(col + 1, n):
				if B[i][col] != 0:
					factor = B[i][col] / pivot
					row_i = B[i]
					row_p = B[col]
					for j in range(col + 1, n):
						row_i[j] -= factor * row_p[j]
		diag_prod = math.prod((B[i][i] for i in range(n)), start=Fraction(sign, 1))
		return diag_prod

	# Repli symbolique (Laplace) si présence d'expressions SymPy
	total = Fraction(0, 1)
	for l in range(n):
		coeff = mat[l][0]
		if not _is_zero_norm(coeff):
			sign = Fraction(-1 if l % 2 else 1, 1)
			minor = det(submatrix(mat, l, 0), max_dim=max_dim)
			total = _c_add(total, _c_mult(_c_mult(sign, coeff), minor))
	return _fraction_if_rational(_sp().simplify(to_sympy(total))) if _is_sympy(total) else total

def cof(M, max_dim=None):
	mat = validate_square_matrix(M, "M")
	n, _ = _dimensions(mat)
	_check_max_dim(n, max_dim)
	if n == 1:
		return [[Fraction(1, 1)]]
	if n == 2:
		a, b = mat[0][0], mat[0][1]
		c_val, d_val = mat[1][0], mat[1][1]
		return [
			[d_val, _c_mult(Fraction(-1, 1), c_val)],
			[_c_mult(Fraction(-1, 1), b), a],
		]
	return [
		[
			_c_mult(
				Fraction(-1 if (l + c) % 2 else 1, 1),
				det(submatrix(mat, l, c), max_dim=max_dim),
			)
			for c in range(n)
		]
		for l in range(n)
	]

def transpose(M):
	mat = validate_matrix_2d(M, "M")
	l, c = _dimensions(mat)
	return [[mat[i][j] for i in range(l)] for j in range(c)]

def inverse(M):
	mat = validate_square_matrix(M, "M")
	n, _ = _dimensions(mat)
	B = [list(mat[i]) + [Fraction(1, 1) if i == j else Fraction(0, 1) for j in range(n)] for i in range(n)]
	reduced, _ = gauss_jordan(B, system_columns=n)
	if any(_is_zero_norm(reduced[i][i]) for i in range(n)):
		raise ValueError("The matrix is not invertible (zero determinant).")
	return [row[n:] for row in reduced]

def _generic_pivot(M, system_columns=None, reduce_full=False):
	mat = validate_matrix_2d(M, "M")
	l, c = _dimensions(mat)
	if system_columns is None:
		nb_cols = c
	else:
		_strict_positive_int(system_columns, f"'system_columns' must be an integer between 1 and {c}.")
		if system_columns > c:
			raise ValueError(f"'system_columns' must be an integer between 1 and {c}.")
		nb_cols = system_columns
	B = [list(row) for row in mat]
	pivot_index = 0
	for col in range(nb_cols):
		if pivot_index >= l:
			break
		pivot_row = max(range(pivot_index, l), key=lambda r: _pivot_key(B[r][col]))
		if _is_zero_norm(B[pivot_row][col]):
			continue
		if pivot_row != pivot_index:
			B[pivot_index], B[pivot_row] = B[pivot_row], B[pivot_index]
		if reduce_full:
			pivot = B[pivot_index][col]
			B[pivot_index] = [_c_div(val, pivot) for val in B[pivot_index]]
			target_rows = (i for i in range(l) if i != pivot_index)
		else:
			target_rows = range(pivot_index + 1, l)
		pivot = B[pivot_index][col]
		for i in target_rows:
			if not _is_zero_norm(B[i][col]):
				factor = _c_div(B[i][col], pivot)
				row_i = B[i]
				row_p = B[pivot_index]
				for j in range(c):
					row_i[j] = _c_sub(row_i[j], _c_mult(factor, row_p[j]))
		pivot_index += 1
	for i in range(l):
		for j in range(c):
			val = B[i][j]
			if _is_sympy(val):
				B[i][j] = _fraction_if_rational(_sp().simplify(val))
	return B, (nb_cols if nb_cols < c else None)

def gauss(M, system_columns=None):
	return _generic_pivot(M, system_columns=system_columns, reduce_full=False)

def gauss_jordan(M, system_columns=None):
	return _generic_pivot(M, system_columns=system_columns, reduce_full=True)

def fast_factorial(m: int) -> int:
	if isinstance(m, bool):
		raise ValueError("m must be a non-negative integer.")
	return math.factorial(m)

def k_choose_n_factored_base(n, k: int, factor_tail: bool = True):
	if not isinstance(k, int) or isinstance(k, bool):
		raise TypeError("k must be a concrete integer.")
	if k < 0:
		return Fraction(0, 1)
	if k == 0:
		return Fraction(1, 1)
	n_exact = to_exact_val(n)
	if isinstance(n_exact, Fraction):
		if n_exact.denominator == 1 and n_exact >= 0:
			# math.comb en C pour les entiers naturels
			return Fraction(math.comb(n_exact.numerator, k), 1)
		prod_num = math.prod((n_exact - i for i in range(k)), start=Fraction(1, 1))
		return prod_num / Fraction(math.factorial(k), 1)
	sp = _sp()
	n_sym = to_sympy(n_exact)
	fact_k = math.factorial(k)
	prod_num = math.prod((n_sym - i for i in range(k)), start=sp.Integer(1))
	expr = sp.Mul(sp.Rational(1, fact_k), prod_num, evaluate=False)
	if factor_tail:
		return _fraction_if_rational(sp.factor(expr))
	return _fraction_if_rational(sp.simplify(expr) if not n_sym.is_Symbol else expr)

def matrix_nilpotency_index(N, max_k=None):
	mat = validate_square_matrix(N, "N")
	n, _ = _dimensions(mat)
	limit = n if max_k is None else max_k
	current = identity(n)
	for k in range(1, limit + 1):
		current = mult(current, mat)
		if all(_is_zero_norm(current[i][j]) for i in range(n) for j in range(n)):
			return k
	return None

def symbolic_power_n(A, sym_n=None, max_k=None):
	sp = _sp()
	if sym_n is None:
		sym_n = sp.Symbol("n", integer=True, nonnegative=True)
	mat = validate_square_matrix(A, "A")
	n, _ = _dimensions(mat)
	lam = mat[0][0]
	if all(_is_zero_norm(_c_sub(mat[i][i], lam)) for i in range(1, n)):
		N = sub(mat, mult(identity(n), scalar=lam))
		idx = matrix_nilpotency_index(N, max_k=max_k)
		if idx is not None:
			result = [[Fraction(0, 1) for _ in range(n)] for _ in range(n)]
			lam_sym = to_sympy(lam)
			for k in range(idx):
				coeff_binom = to_sympy(k_choose_n_factored_base(sym_n, k))
				factor = sp.simplify(coeff_binom * (lam_sym ** (sym_n - k)))
				result = add(result, mult(power(N, k), scalar=factor))
			return result, f"Binomial theorem (A = {fmt_val(lam)}*I + N, N^{idx} = 0)"
	sp_mat = sp.Matrix(n, n, lambda i, j: to_sympy(mat[i][j]))
	try:
		res_sp = sp.simplify(sp_mat ** sym_n)
		return _matrix(n, n, lambda i, j: to_exact_val(res_sp[i, j])), "Diagonalisation / Jordan form (SymPy)"
	except Exception as exc:
		raise ValueError(f"Cannot compute A^n symbolically: {exc}") from exc

def _read_input(message):
	try:
		return input(f"{message.rstrip(' :')} : ")
	except (EOFError, KeyboardInterrupt):
		log_warning("user-stopped program.")
		sys.exit(0)

def _ask_int(message):
	while True:
		try:
			return int(_read_input(message).strip())
		except ValueError:
			log_error("Invalid integer.")

def _ask_positive_int(message):
	while True:
		val = _ask_int(message)
		if val > 0:
			return val
		log_error("Integer > 0 required.")

def input_matrix_manually(name="M", l=None, c=None):
	if l is None and c is None:
		n = _ask_positive_int(f"Size {name} (n x n) : ")
		l = c = n
	elif l is None:
		l = _ask_positive_int(f"Rows {name} : ")
	elif c is None:
		c = _ask_positive_int(f"Columns {name} : ")
	print(f"\n--- {name} ({l}x{c}) | '1 -2 3/4' or '1+2*i, 0, a' ---")
	rows = []
	for i in range(l):
		while True:
			raw_line = _read_input(f"L{i + 1}/{l} : ").strip()
			elements = [el.strip() for el in (raw_line.split(",") if "," in raw_line else raw_line.split()) if el.strip()]
			if len(elements) != c:
				log_error(f"Expected {c}, got {len(elements)}.")
				continue
			try:
				rows.append([to_exact_val(el) for el in elements])
				break
			except Exception as exc:
				log_error(f"{exc}")
	return validate_matrix_2d(rows, name=name)

def _ask_scalar(name="k", allow_zero=True):
	while True:
		user_input = _read_input(f"Scalar {name} : ").strip()
		try:
			return validate_scalar(user_input, name=name, allow_zero=allow_zero)
		except Exception as exc:
			log_error(f"{exc}")

def run_menu_operation(choice):
	if choice in {"1", "2"}:
		l = _ask_positive_int("Number of rows of A and B: ")
		c = _ask_positive_int("Number of columns of A and B: ")
		A = input_matrix_manually("A", l=l, c=c)
		B = input_matrix_manually("B", l=l, c=c)
		if choice == "1":
			display_matrix("A + B", add(A, B))
		else:
			display_matrix("A - B", sub(A, B))
	elif choice == "3":
		print("\n--- [mult] 1: A * B | 2: A * k ---")
		sub_choice = _read_input("Mode : ").strip()
		if sub_choice == "1":
			l = _ask_positive_int("Number of rows of A: ")
			c = _ask_positive_int("Number of columns of A | Number of rows of B: ")
			m = _ask_positive_int("Number of columns of B: ")
			A = input_matrix_manually("A", l=l, c=c)
			B = input_matrix_manually("B", l=c, c=m)
			display_matrix("A * B", mult(A, B=B))
		elif sub_choice == "2":
			l = _ask_positive_int("Number of rows of A: ")
			c = _ask_positive_int("Number of columns of A: ")
			A = input_matrix_manually("A", l=l, c=c)
			s = _ask_scalar("k", allow_zero=True)
			display_matrix(f"A * ({fmt_val(s)})", mult(A, scalar=s))
		else:
			log_error("Invalid mode.")
	elif choice == "4":
		print("\n--- [div] 1: A / B | 2: A / k ---")
		sub_choice = _read_input("Mode : ").strip()
		if sub_choice == "1":
			A = input_matrix_manually("A")
			B = input_matrix_manually("B")
			display_matrix("A / B", div(A, B=B))
		elif sub_choice == "2":
			A = input_matrix_manually("A")
			s = _ask_scalar("k", allow_zero=False)
			display_matrix(f"A / ({fmt_val(s)})", div(A, scalar=s))
		else:
			log_error("Invalid mode.")
	elif choice == "5":
		print("\n--- [power] A ^ k ---")
		A = input_matrix_manually("A")
		k = _ask_int("Exponent k: ")
		display_matrix(f"A ^ ({k})", power(A, k))
	elif choice == "6":
		print("\n--- [det] det(A) ---")
		A = input_matrix_manually("A")
		display_matrix("det(A)", det(A))
	elif choice == "7":
		print("\n--- [cof] cof(A) ---")
		A = input_matrix_manually("A")
		display_matrix("cof(A)", cof(A))
	elif choice == "8":
		print("\n--- [transpose] A ^ T ---")
		A = input_matrix_manually("A")
		display_matrix("A ^ T", transpose(A))
	elif choice == "9":
		print("\n--- [inverse] A ^ (-1) ---")
		A = input_matrix_manually("A")
		display_matrix("A ^ (-1)", inverse(A))
	elif choice == "10":
		print("\n--- [gauss] Gauss AX = B ---")
		A = input_matrix_manually("A")
		n, _ = _dimensions(A)
		B = input_matrix_manually("B", l=n, c=1)
		augmented = [A[i] + B[i] for i in range(n)]
		g, sep = gauss_jordan(augmented, system_columns=n)
		display_matrix("Gauss", g, sep=sep)
	elif choice == "11":
		print("\n--- [gauss_jordan] Gauss-Jordan [A | I] ---")
		A = input_matrix_manually("A")
		n, _ = _dimensions(A)
		I = identity(n)
		augmented = [A[i] + I[i] for i in range(n)]
		gj, sep = gauss_jordan(augmented, system_columns=n)
		display_matrix("Gauss-Jordan", gj, sep=sep)
	elif choice == "12":
		print("\n--- [power_n] A ^ n ---")
		A = input_matrix_manually("A")
		An, method = symbolic_power_n(A)
		log_info(f"Method: {method}")
		display_matrix("A ^ n", An)

MENU_OPERATIONS = [
	("1", "add           --> A + B"),
	("2", "sub           --> A - B"),
	("3", "mult          --> A * B | A * k"),
	("4", "div           --> A / B | A / k"),
	("5", "power         --> A ^ k"),
	("6", "det           --> Determinant"),
	("7", "cof           --> Cofactor matrix"),
	("8", "transpose     --> Transpose"),
	("9", "inverse       --> Inverse"),
	("10", "gauss         --> AX = B, [A | B --> I | X]"),
	("11", "gauss_jordan  --> A | I --> I | A^(-1)"),
	("12", "power_n       --> A ^ n"),
	("0", "quit"),
]

def main():
	while True:
		print("\n--- Operations menu ---")
		for code, label in MENU_OPERATIONS:
			print(f"  {code.strip():>2}. {label}")
		choice = _read_input("Operation").strip()
		if choice == "0":
			break
		valid_codes = {code for code, _ in MENU_OPERATIONS}
		if choice not in valid_codes:
			log_error("Invalid choice.")
			continue
		try:
			run_menu_operation(choice)
		except Exception as exc:
			log_error(f"{exc}")

if __name__ == "__main__":
	main()
