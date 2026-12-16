"""validators.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_slip_models import OffshoreSlip


def check_slip_no(rec: OffshoreSlip) -> list:
    problems = []
    if not rec.slip_no or not rec.slip_no.strip():
        problems.append('slip no is required')
    elif len(rec.slip_no) > 12:
        problems.append('slip no is longer than 12 characters')
    return problems


def check_offshore_ref(rec: OffshoreSlip) -> list:
    problems = []
    if not rec.offshore_ref or not rec.offshore_ref.strip():
        problems.append('offshore ref is required')
    elif len(rec.offshore_ref) > 16:
        problems.append('offshore ref is longer than 16 characters')
    return problems


def check_sum_insured(rec: OffshoreSlip) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_line_count(rec: OffshoreSlip) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_settlement_date(rec: OffshoreSlip) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_vessel_name(rec: OffshoreSlip) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_net_amount(rec: OffshoreSlip) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_container_count(rec: OffshoreSlip) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_status_code(rec: OffshoreSlip) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_created_ts(rec: OffshoreSlip) -> list:
    problems = []
    if rec.created_ts is None:
        problems.append('created ts is required')
    return problems


def check_peril_code(rec: OffshoreSlip) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_reserve_amount(rec: OffshoreSlip) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_effective_date(rec: OffshoreSlip) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_sum_insured_2(rec: OffshoreSlip) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def is_offshore_slip_within_tolerance_14(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore slip archives for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_slip_within_tolerance_15(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore slip screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_slip_no_2(rec: OffshoreSlip) -> list:
    problems = []
    if not rec.slip_no or not rec.slip_no.strip():
        problems.append('slip no is required')
    elif len(rec.slip_no) > 12:
        problems.append('slip no is longer than 12 characters')
    return problems


def check_vessel_name_2(rec: OffshoreSlip) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def is_offshore_slip_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore slip loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


