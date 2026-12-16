"""validators.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .liability_lineslip_models import LiabilityLineslip


def check_lineslip_no(rec: LiabilityLineslip) -> list:
    problems = []
    if not rec.lineslip_no or not rec.lineslip_no.strip():
        problems.append('lineslip no is required')
    elif len(rec.lineslip_no) > 12:
        problems.append('lineslip no is longer than 12 characters')
    return problems


def check_liability_ref(rec: LiabilityLineslip) -> list:
    problems = []
    if not rec.liability_ref or not rec.liability_ref.strip():
        problems.append('liability ref is required')
    elif len(rec.liability_ref) > 10:
        problems.append('liability ref is longer than 10 characters')
    return problems


def check_insured_name(rec: LiabilityLineslip) -> list:
    problems = []
    if not rec.insured_name or not rec.insured_name.strip():
        problems.append('insured name is required')
    elif len(rec.insured_name) > 60:
        problems.append('insured name is longer than 60 characters')
    return problems


def check_status_code(rec: LiabilityLineslip) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_country_code(rec: LiabilityLineslip) -> list:
    problems = []
    if not rec.country_code or not rec.country_code.strip():
        problems.append('country code is required')
    elif len(rec.country_code) > 2:
        problems.append('country code is longer than 2 characters')
    return problems


def check_peril_code(rec: LiabilityLineslip) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def check_rate_pct(rec: LiabilityLineslip) -> list:
    problems = []
    if rec.rate_pct is None or rec.rate_pct < 0:
        problems.append('rate pct must be zero or more')
    return problems


def check_cargo_class(rec: LiabilityLineslip) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_port_of_loading(rec: LiabilityLineslip) -> list:
    problems = []
    if not rec.port_of_loading or not rec.port_of_loading.strip():
        problems.append('port of loading is required')
    elif len(rec.port_of_loading) > 5:
        problems.append('port of loading is longer than 5 characters')
    return problems


def check_lineslip_no_2(rec: LiabilityLineslip) -> list:
    problems = []
    if not rec.lineslip_no or not rec.lineslip_no.strip():
        problems.append('lineslip no is required')
    elif len(rec.lineslip_no) > 12:
        problems.append('lineslip no is longer than 12 characters')
    return problems


def is_liability_lineslip_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability lineslip allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def check_peril_code_2(rec: LiabilityLineslip) -> list:
    problems = []
    if not rec.peril_code or not rec.peril_code.strip():
        problems.append('peril code is required')
    elif len(rec.peril_code) > 4:
        problems.append('peril code is longer than 4 characters')
    return problems


def is_liability_lineslip_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability lineslip approves for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_lineslip_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability lineslip loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_status_code_2(rec: LiabilityLineslip) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_cargo_class_2(rec: LiabilityLineslip) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


