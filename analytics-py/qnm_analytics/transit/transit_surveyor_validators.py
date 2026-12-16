"""validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .transit_surveyor_models import TransitSurveyor


def check_surveyor_no(rec: TransitSurveyor) -> list:
    problems = []
    if not rec.surveyor_no or not rec.surveyor_no.strip():
        problems.append('surveyor no is required')
    elif len(rec.surveyor_no) > 12:
        problems.append('surveyor no is longer than 12 characters')
    return problems


def check_transit_ref(rec: TransitSurveyor) -> list:
    problems = []
    if not rec.transit_ref or not rec.transit_ref.strip():
        problems.append('transit ref is required')
    elif len(rec.transit_ref) > 16:
        problems.append('transit ref is longer than 16 characters')
    return problems


def check_deductible_amount(rec: TransitSurveyor) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_rate_pct(rec: TransitSurveyor) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_gross_amount(rec: TransitSurveyor) -> list:
    problems = []
    if rec.gross_amount is None or rec.gross_amount < 0:
        problems.append('gross amount must be zero or more')
    return problems


def check_approved_flag(rec: TransitSurveyor) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_peril_code(rec: TransitSurveyor) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_line_count(rec: TransitSurveyor) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_country_code(rec: TransitSurveyor) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_surveyor_no_2(rec: TransitSurveyor) -> list:
    problems = []
    if not rec.surveyor_no or not rec.surveyor_no.strip():
        problems.append('surveyor no is required')
    elif len(rec.surveyor_no) > 12:
        problems.append('surveyor no is longer than 12 characters')
    return problems


def is_transit_surveyor_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit surveyor recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_approved_flag_2(rec: TransitSurveyor) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_peril_code_2(rec: TransitSurveyor) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def is_transit_surveyor_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit surveyor reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_surveyor_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit surveyor archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_deductible_amount_2(rec: TransitSurveyor) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_deductible_amount_3(rec: TransitSurveyor) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def is_transit_surveyor_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit surveyor reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_surveyor_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit surveyor recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_deductible_amount_4(rec: TransitSurveyor) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


