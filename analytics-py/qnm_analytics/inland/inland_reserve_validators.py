"""validators.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .inland_reserve_models import InlandReserve


def check_reserve_no(rec: InlandReserve) -> list:
    problems = []
    if not rec.reserve_no or not rec.reserve_no.strip():
        problems.append('reserve no is required')
    elif len(rec.reserve_no) > 12:
        problems.append('reserve no is longer than 12 characters')
    return problems


def check_inland_ref(rec: InlandReserve) -> list:
    problems = []
    if not rec.inland_ref or not rec.inland_ref.strip():
        problems.append('inland ref is required')
    elif len(rec.inland_ref) > 16:
        problems.append('inland ref is longer than 16 characters')
    return problems


def check_updated_ts(rec: InlandReserve) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_quantity(rec: InlandReserve) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_cancelled_flag(rec: InlandReserve) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_priority(rec: InlandReserve) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_vessel_name(rec: InlandReserve) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_expiry_date(rec: InlandReserve) -> list:
    problems = []
    if rec.expiry_date is None:
        problems.append('expiry date is required')
    return problems


def check_tax_amount(rec: InlandReserve) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_port_of_loading(rec: InlandReserve) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_treaty_ref(rec: InlandReserve) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_status_code(rec: InlandReserve) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_sum_insured(rec: InlandReserve) -> list:
    problems = []
    if rec.sum_insured is None or rec.sum_insured < 0:
        problems.append('sum insured must be zero or more')
    return problems


def check_peril_code(rec: InlandReserve) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def is_inland_reserve_within_tolerance_13(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland reserve loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


