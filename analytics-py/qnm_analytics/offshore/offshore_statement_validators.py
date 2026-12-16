"""validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_statement_models import OffshoreStatement


def check_statement_no(rec: OffshoreStatement) -> list:
    problems = []
    if not rec.statement_no or not rec.statement_no.strip():
        problems.append('statement no is required')
    elif len(rec.statement_no) > 12:
        problems.append('statement no is longer than 12 characters')
    return problems


def check_offshore_ref(rec: OffshoreStatement) -> list:
    problems = []
    if not rec.offshore_ref or not rec.offshore_ref.strip():
        problems.append('offshore ref is required')
    elif len(rec.offshore_ref) > 10:
        problems.append('offshore ref is longer than 10 characters')
    return problems


def check_updated_ts(rec: OffshoreStatement) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_remarks(rec: OffshoreStatement) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_created_ts(rec: OffshoreStatement) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_priority(rec: OffshoreStatement) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_deductible_amount(rec: OffshoreStatement) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_gross_weight_kg(rec: OffshoreStatement) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_line_count(rec: OffshoreStatement) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_offshore_ref_2(rec: OffshoreStatement) -> list:
    problems = []
    if not rec.offshore_ref or not rec.offshore_ref.strip():
        problems.append('offshore ref is required')
    elif len(rec.offshore_ref) > 10:
        problems.append('offshore ref is longer than 10 characters')
    return problems


def is_offshore_statement_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore statement reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_statement_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore statement reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_line_count_2(rec: OffshoreStatement) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_deductible_amount_2(rec: OffshoreStatement) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_priority_2(rec: OffshoreStatement) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def is_offshore_statement_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore statement enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_remarks_2(rec: OffshoreStatement) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def is_offshore_statement_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore statement enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_statement_no_2(rec: OffshoreStatement) -> list:
    problems = []
    if not rec.statement_no or not rec.statement_no.strip():
        problems.append('statement no is required')
    elif len(rec.statement_no) > 12:
        problems.append('statement no is longer than 12 characters')
    return problems


def is_offshore_statement_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore statement approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


