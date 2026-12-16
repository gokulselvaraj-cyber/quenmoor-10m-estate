"""validators.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_lineslip_models import OffshoreLineslip


def check_lineslip_no(rec: OffshoreLineslip) -> list:
    problems = []
    if not rec.lineslip_no or not rec.lineslip_no.strip():
        problems.append('lineslip no is required')
    elif len(rec.lineslip_no) > 12:
        problems.append('lineslip no is longer than 12 characters')
    return problems


def check_offshore_ref(rec: OffshoreLineslip) -> list:
    problems = []
    if not rec.offshore_ref or not rec.offshore_ref.strip():
        problems.append('offshore ref is required')
    elif len(rec.offshore_ref) > 10:
        problems.append('offshore ref is longer than 10 characters')
    return problems


def check_peril_code(rec: OffshoreLineslip) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_treaty_ref(rec: OffshoreLineslip) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_broker_ref(rec: OffshoreLineslip) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_port_of_discharge(rec: OffshoreLineslip) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_net_amount(rec: OffshoreLineslip) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_line_count(rec: OffshoreLineslip) -> list:
    problems = []
    if rec.line_count is None or rec.line_count < 0:
        problems.append('line count must be zero or more')
    return problems


def check_rate_pct(rec: OffshoreLineslip) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_remarks(rec: OffshoreLineslip) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_container_count(rec: OffshoreLineslip) -> list:
    problems = []
    if rec.container_count is None or rec.container_count < 0:
        problems.append('container count must be zero or more')
    return problems


def check_lien_flag(rec: OffshoreLineslip) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_tax_amount(rec: OffshoreLineslip) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def is_offshore_lineslip_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore lineslip flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_lineslip_within_tolerance_12(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore lineslip recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_lien_flag_2(rec: OffshoreLineslip) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_lien_flag_3(rec: OffshoreLineslip) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_tax_amount_2(rec: OffshoreLineslip) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_tax_amount_3(rec: OffshoreLineslip) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_lien_flag_4(rec: OffshoreLineslip) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_port_of_discharge_2(rec: OffshoreLineslip) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


