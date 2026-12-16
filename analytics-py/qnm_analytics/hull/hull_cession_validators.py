"""validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_cession_models import HullCession


def check_cession_no(rec: HullCession) -> list:
    problems = []
    if not rec.cession_no or not rec.cession_no.strip():
        problems.append('cession no is required')
    elif len(rec.cession_no) > 12:
        problems.append('cession no is longer than 12 characters')
    return problems


def check_hull_ref(rec: HullCession) -> list:
    problems = []
    if not rec.hull_ref or not rec.hull_ref.strip():
        problems.append('hull ref is required')
    elif len(rec.hull_ref) > 16:
        problems.append('hull ref is longer than 16 characters')
    return problems


def check_remarks(rec: HullCession) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_peril_code(rec: HullCession) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_approved_flag(rec: HullCession) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_tax_amount(rec: HullCession) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_cancelled_flag(rec: HullCession) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_priority(rec: HullCession) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_gross_amount(rec: HullCession) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_gross_amount_2(rec: HullCession) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def is_hull_cession_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull cession reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_priority_2(rec: HullCession) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_cession_no_2(rec: HullCession) -> list:
    problems = []
    if not rec.cession_no or not rec.cession_no.strip():
        problems.append('cession no is required')
    elif len(rec.cession_no) > 12:
        problems.append('cession no is longer than 12 characters')
    return problems


def check_hull_ref_2(rec: HullCession) -> list:
    problems = []
    if not rec.hull_ref or not rec.hull_ref.strip():
        problems.append('hull ref is required')
    elif len(rec.hull_ref) > 16:
        problems.append('hull ref is longer than 16 characters')
    return problems


def is_hull_cession_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull cession enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_cession_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull cession validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_gross_amount_3(rec: HullCession) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_cession_no_3(rec: HullCession) -> list:
    problems = []
    if not rec.cession_no or not rec.cession_no.strip():
        problems.append('cession no is required')
    elif len(rec.cession_no) > 12:
        problems.append('cession no is longer than 12 characters')
    return problems


def is_hull_cession_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull cession validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


