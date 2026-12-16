"""validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .marine_reserve_models import MarineReserve


def check_reserve_no(rec: MarineReserve) -> list:
    problems = []
    if not rec.reserve_no or not rec.reserve_no.strip():
        problems.append('reserve no is required')
    elif len(rec.reserve_no) > 12:
        problems.append('reserve no is longer than 12 characters')
    return problems


def check_marine_ref(rec: MarineReserve) -> list:
    problems = []
    if not rec.marine_ref or not rec.marine_ref.strip():
        problems.append('marine ref is required')
    elif len(rec.marine_ref) > 16:
        problems.append('marine ref is longer than 16 characters')
    return problems


def check_vessel_name(rec: MarineReserve) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_status_code(rec: MarineReserve) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_reserve_amount(rec: MarineReserve) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_treaty_ref(rec: MarineReserve) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_cancelled_flag(rec: MarineReserve) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_rate_pct(rec: MarineReserve) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_lien_flag(rec: MarineReserve) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def is_marine_reserve_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine reserve reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_lien_flag_2(rec: MarineReserve) -> list:
    problems = []
    pass  # flags are always valid
    return problems


