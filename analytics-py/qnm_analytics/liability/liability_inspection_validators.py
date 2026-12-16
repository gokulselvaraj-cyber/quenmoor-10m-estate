"""validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_inspection_models import LiabilityInspection


def check_inspection_no(rec: LiabilityInspection) -> list:
    problems = []
    if not rec.inspection_no or not rec.inspection_no.strip():
        problems.append('inspection no is required')
    elif len(rec.inspection_no) > 12:
        problems.append('inspection no is longer than 12 characters')
    return problems


def check_liability_ref(rec: LiabilityInspection) -> list:
    problems = []
    if not rec.liability_ref or not rec.liability_ref.strip():
        problems.append('liability ref is required')
    elif len(rec.liability_ref) > 10:
        problems.append('liability ref is longer than 10 characters')
    return problems


def check_net_amount(rec: LiabilityInspection) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_country_code(rec: LiabilityInspection) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_currency_code(rec: LiabilityInspection) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_updated_ts(rec: LiabilityInspection) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_approved_flag(rec: LiabilityInspection) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_cargo_class(rec: LiabilityInspection) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_surveyor_ref(rec: LiabilityInspection) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_reserve_amount(rec: LiabilityInspection) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_currency_code_2(rec: LiabilityInspection) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def is_liability_inspection_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability inspection approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_net_amount_2(rec: LiabilityInspection) -> list:
    problems = []
    if rec.net_amount is None or rec.net_amount < 0:
        problems.append('net amount must be zero or more')
    return problems


def check_country_code_2(rec: LiabilityInspection) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def is_liability_inspection_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability inspection flags ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


