"""validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .hull_inspection_models import HullInspection


def check_inspection_no(rec: HullInspection) -> list:
    problems = []
    if not rec.inspection_no or not rec.inspection_no.strip():
        problems.append('inspection no is required')
    elif len(rec.inspection_no) > 12:
        problems.append('inspection no is longer than 12 characters')
    return problems


def check_hull_ref(rec: HullInspection) -> list:
    problems = []
    if not rec.hull_ref or not rec.hull_ref.strip():
        problems.append('hull ref is required')
    elif len(rec.hull_ref) > 12:
        problems.append('hull ref is longer than 12 characters')
    return problems


def check_priority(rec: HullInspection) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_created_ts(rec: HullInspection) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_approved_flag(rec: HullInspection) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_deductible_amount(rec: HullInspection) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_gross_weight_kg(rec: HullInspection) -> list:
    problems = []
    if rec.gross_weight_kg is None or rec.gross_weight_kg < 0:
        problems.append('gross weight kg must be zero or more')
    return problems


def check_effective_date(rec: HullInspection) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_expiry_date(rec: HullInspection) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_tax_amount(rec: HullInspection) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_remarks(rec: HullInspection) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_status_code(rec: HullInspection) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_updated_ts(rec: HullInspection) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def is_hull_inspection_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull inspection validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_inspection_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull inspection archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_inspection_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull inspection allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_updated_ts_2(rec: HullInspection) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_hull_ref_2(rec: HullInspection) -> list:
    problems = []
    if not rec.hull_ref or not rec.hull_ref.strip():
        problems.append('hull ref is required')
    elif len(rec.hull_ref) > 12:
        problems.append('hull ref is longer than 12 characters')
    return problems


def check_deductible_amount_2(rec: HullInspection) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


