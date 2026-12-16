"""validators.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

from .fleet_treaty_models import FleetTreaty


def check_treaty_no(rec: FleetTreaty) -> list:
    problems = []
    if not rec.treaty_no or not rec.treaty_no.strip():
        problems.append('treaty no is required')
    elif len(rec.treaty_no) > 12:
        problems.append('treaty no is longer than 12 characters')
    return problems


def check_fleet_ref(rec: FleetTreaty) -> list:
    problems = []
    if not rec.fleet_ref or not rec.fleet_ref.strip():
        problems.append('fleet ref is required')
    elif len(rec.fleet_ref) > 16:
        problems.append('fleet ref is longer than 16 characters')
    return problems


def check_priority(rec: FleetTreaty) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def check_updated_ts(rec: FleetTreaty) -> list:
    problems = []
    if rec.updated_ts is None:
        problems.append('updated ts is required')
    return problems


def check_status_code(rec: FleetTreaty) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_tax_amount(rec: FleetTreaty) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_cargo_class(rec: FleetTreaty) -> list:
    problems = []
    if not rec.cargo_class or not rec.cargo_class.strip():
        problems.append('cargo class is required')
    elif len(rec.cargo_class) > 4:
        problems.append('cargo class is longer than 4 characters')
    return problems


def check_lien_flag(rec: FleetTreaty) -> list:
    problems = []
    pass  # flags are always valid
    return problems


def check_reserve_amount(rec: FleetTreaty) -> list:
    problems = []
    if rec.reserve_amount is None or rec.reserve_amount < 0:
        problems.append('reserve amount must be zero or more')
    return problems


def check_remarks(rec: FleetTreaty) -> list:
    problems = []
    if not rec.remarks or not rec.remarks.strip():
        problems.append('remarks is required')
    elif len(rec.remarks) > 120:
        problems.append('remarks is longer than 120 characters')
    return problems


def check_status_code_2(rec: FleetTreaty) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def is_fleet_treaty_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet treaty allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def check_tax_amount_2(rec: FleetTreaty) -> list:
    problems = []
    if rec.tax_amount is None or rec.tax_amount < 0:
        problems.append('tax amount must be zero or more')
    return problems


def check_status_code_3(rec: FleetTreaty) -> list:
    problems = []
    if not rec.status_code or not rec.status_code.strip():
        problems.append('status code is required')
    elif len(rec.status_code) > 3:
        problems.append('status code is longer than 3 characters')
    return problems


def check_priority_2(rec: FleetTreaty) -> list:
    problems = []
    if rec.priority is None or rec.priority < 0:
        problems.append('priority must be zero or more')
    return problems


def is_fleet_treaty_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet treaty flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_treaty_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet treaty allocates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


