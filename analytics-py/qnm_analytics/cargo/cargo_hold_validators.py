"""validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .cargo_hold_models import CargoHold


def check_hold_no(rec: CargoHold) -> list:
    problems = []
    if not rec.hold_no or not rec.hold_no.strip():
        problems.append('hold no is required')
    elif len(rec.hold_no) > 12:
        problems.append('hold no is longer than 12 characters')
    return problems


def check_cargo_ref(rec: CargoHold) -> list:
    problems = []
    if not rec.cargo_ref or not rec.cargo_ref.strip():
        problems.append('cargo ref is required')
    elif len(rec.cargo_ref) > 10:
        problems.append('cargo ref is longer than 10 characters')
    return problems


def check_container_count(rec: CargoHold) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_line_count(rec: CargoHold) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_settlement_date(rec: CargoHold) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_rate_pct(rec: CargoHold) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_created_by(rec: CargoHold) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_approved_flag(rec: CargoHold) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_remarks(rec: CargoHold) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_gross_amount(rec: CargoHold) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_lien_flag(rec: CargoHold) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_cancelled_flag(rec: CargoHold) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def is_cargo_hold_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo hold approves for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_approved_flag_2(rec: CargoHold) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_line_count_2(rec: CargoHold) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def is_cargo_hold_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo hold reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_hold_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo hold loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_approved_flag_3(rec: CargoHold) -> list:
    problems = []
    pass  # flags are always valid
    return problems


