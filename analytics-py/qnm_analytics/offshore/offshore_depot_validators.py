"""validators.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_depot_models import OffshoreDepot


def check_depot_no(rec: OffshoreDepot) -> list:
    problems = []
    if not rec.depot_no or not rec.depot_no.strip():
        problems.append('depot no is required')
    elif len(rec.depot_no) > 12:
        problems.append('depot no is longer than 12 characters')
    return problems


def check_offshore_ref(rec: OffshoreDepot) -> list:
    problems = []
    if not rec.offshore_ref or not rec.offshore_ref.strip():
        problems.append('offshore ref is required')
    elif len(rec.offshore_ref) > 12:
        problems.append('offshore ref is longer than 12 characters')
    return problems


def check_settlement_date(rec: OffshoreDepot) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_rate_pct(rec: OffshoreDepot) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_quantity(rec: OffshoreDepot) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_port_of_loading(rec: OffshoreDepot) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_peril_code(rec: OffshoreDepot) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_status_code(rec: OffshoreDepot) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_cargo_class(rec: OffshoreDepot) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_line_count(rec: OffshoreDepot) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_peril_code_2(rec: OffshoreDepot) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_offshore_ref_2(rec: OffshoreDepot) -> list:
    problems = []
    if not rec.offshore_ref or not rec.offshore_ref.strip():
        problems.append('offshore ref is required')
    elif len(rec.offshore_ref) > 12:
        problems.append('offshore ref is longer than 12 characters')
    return problems


def is_offshore_depot_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore depot posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_peril_code_3(rec: OffshoreDepot) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def is_offshore_depot_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore depot enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def check_offshore_ref_3(rec: OffshoreDepot) -> list:
    problems = []
    if not rec.offshore_ref or not rec.offshore_ref.strip():
        problems.append('offshore ref is required')
    elif len(rec.offshore_ref) > 12:
        problems.append('offshore ref is longer than 12 characters')
    return problems


def check_rate_pct_2(rec: OffshoreDepot) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_settlement_date_2(rec: OffshoreDepot) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_line_count_2(rec: OffshoreDepot) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


