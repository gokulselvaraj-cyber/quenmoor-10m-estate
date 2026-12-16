"""validators.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_salvage_models import LiabilitySalvage


def check_salvage_no(rec: LiabilitySalvage) -> list:
    problems = []
    if not rec.salvage_no or not rec.salvage_no.strip():
        problems.append('salvage no is required')
    elif len(rec.salvage_no) > 12:
        problems.append('salvage no is longer than 12 characters')
    return problems


def check_liability_ref(rec: LiabilitySalvage) -> list:
    problems = []
    if not rec.liability_ref or not rec.liability_ref.strip():
        problems.append('liability ref is required')
    elif len(rec.liability_ref) > 12:
        problems.append('liability ref is longer than 12 characters')
    return problems


def check_priority(rec: LiabilitySalvage) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_vessel_name(rec: LiabilitySalvage) -> list:
    problems = []
    if not rec.vessel_name or not rec.vessel_name.strip():
        problems.append('vessel name is required')
    elif len(rec.vessel_name) > 40:
        problems.append('vessel name is longer than 40 characters')
    return problems


def check_currency_code(rec: LiabilitySalvage) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_voyage_ref(rec: LiabilitySalvage) -> list:
    problems = []
    if not rec.voyage_ref or not rec.voyage_ref.strip():
        problems.append('voyage ref is required')
    elif len(rec.voyage_ref) > 16:
        problems.append('voyage ref is longer than 16 characters')
    return problems


def check_port_of_discharge(rec: LiabilitySalvage) -> list:
    problems = []
    if not rec.port_of_discharge or not rec.port_of_discharge.strip():
        problems.append('port of discharge is required')
    elif len(rec.port_of_discharge) > 5:
        problems.append('port of discharge is longer than 5 characters')
    return problems


def check_surveyor_ref(rec: LiabilitySalvage) -> list:
    problems = []
    if not rec.surveyor_ref or not rec.surveyor_ref.strip():
        problems.append('surveyor ref is required')
    elif len(rec.surveyor_ref) > 12:
        problems.append('surveyor ref is longer than 12 characters')
    return problems


def check_effective_date(rec: LiabilitySalvage) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def check_treaty_ref(rec: LiabilitySalvage) -> list:
    problems = []
    if not rec.treaty_ref or not rec.treaty_ref.strip():
        problems.append('treaty ref is required')
    elif len(rec.treaty_ref) > 12:
        problems.append('treaty ref is longer than 12 characters')
    return problems


def check_priority_2(rec: LiabilitySalvage) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_currency_code_2(rec: LiabilitySalvage) -> list:
    problems = []
    if not rec.currency_code or not rec.currency_code.strip():
        problems.append('currency code is required')
    elif len(rec.currency_code) > 3:
        problems.append('currency code is longer than 3 characters')
    return problems


def check_effective_date_2(rec: LiabilitySalvage) -> list:
    problems = []
    if rec.effective_date is None:
        problems.append('effective date is required')
    return problems


def is_liability_salvage_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability salvage reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_salvage_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability salvage screens for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_salvage_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability salvage extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


