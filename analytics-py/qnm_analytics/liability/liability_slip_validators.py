"""validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_slip_models import LiabilitySlip


def check_slip_no(rec: LiabilitySlip) -> list:
    problems = []
    if not rec.slip_no or not rec.slip_no.strip():
        problems.append('slip no is required')
    elif len(rec.slip_no) > 12:
        problems.append('slip no is longer than 12 characters')
    return problems


def check_liability_ref(rec: LiabilitySlip) -> list:
    problems = []
    if not rec.liability_ref or not rec.liability_ref.strip():
        problems.append('liability ref is required')
    elif len(rec.liability_ref) > 16:
        problems.append('liability ref is longer than 16 characters')
    return problems


def check_reserve_amount(rec: LiabilitySlip) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_expiry_date(rec: LiabilitySlip) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_rate_pct(rec: LiabilitySlip) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_approved_flag(rec: LiabilitySlip) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_lien_flag(rec: LiabilitySlip) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_created_by(rec: LiabilitySlip) -> list:
    problems = []
    if not rec.created_by or not rec.created_by.strip():
        problems.append('created by is required')
    elif len(rec.created_by) > 12:
        problems.append('created by is longer than 12 characters')
    return problems


def check_updated_ts(rec: LiabilitySlip) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_tax_amount(rec: LiabilitySlip) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_line_count(rec: LiabilitySlip) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_insured_name(rec: LiabilitySlip) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_effective_date(rec: LiabilitySlip) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_updated_ts_2(rec: LiabilitySlip) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def is_liability_slip_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability slip allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_updated_ts_3(rec: LiabilitySlip) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_line_count_2(rec: LiabilitySlip) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def is_liability_slip_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability slip reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_approved_flag_2(rec: LiabilitySlip) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def is_liability_slip_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability slip loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


