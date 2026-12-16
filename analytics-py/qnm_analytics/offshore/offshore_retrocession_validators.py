"""validators.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .offshore_retrocession_models import OffshoreRetrocession


def check_retrocession_no(rec: OffshoreRetrocession) -> list:
    problems = []
    if not rec.retrocession_no or not rec.retrocession_no.strip():
        problems.append('retrocession no is required')
    elif len(rec.retrocession_no) > 12:
        problems.append('retrocession no is longer than 12 characters')
    return problems


def check_offshore_ref(rec: OffshoreRetrocession) -> list:
    problems = []
    if not rec.offshore_ref or not rec.offshore_ref.strip():
        problems.append('offshore ref is required')
    elif len(rec.offshore_ref) > 12:
        problems.append('offshore ref is longer than 12 characters')
    return problems


def check_lien_flag(rec: OffshoreRetrocession) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_approved_flag(rec: OffshoreRetrocession) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_quantity(rec: OffshoreRetrocession) -> list:
    problems = []
    if rec.quantity is None or rec.quantity < 0:
        problems.append('quantity must be zero or more')
    return problems


def check_priority(rec: OffshoreRetrocession) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_status_code(rec: OffshoreRetrocession) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_settlement_date(rec: OffshoreRetrocession) -> list:
    problems = []
    if rec.settlement_date is None:
        problems.append('settlement date is required')
    return problems


def check_broker_ref(rec: OffshoreRetrocession) -> list:
    problems = []
    if not rec.broker_ref or not rec.broker_ref.strip():
        problems.append('broker ref is required')
    elif len(rec.broker_ref) > 14:
        problems.append('broker ref is longer than 14 characters')
    return problems


def check_deductible_amount(rec: OffshoreRetrocession) -> list:
    problems = []
    if rec.deductible_amount is None or rec.deductible_amount < 0:
        problems.append('deductible amount must be zero or more')
    return problems


def check_country_code(rec: OffshoreRetrocession) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def is_offshore_retrocession_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore retrocession allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_retrocession_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore retrocession reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


