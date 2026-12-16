"""models.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ProjectCarrier:
    """Project carrier record as loaded from the policy database."""

    carrier_no: str
    project_ref: str
    deductible_amount: Decimal
    lien_flag: bool
    voyage_ref: str
    currency_code: str
    priority: int
    insured_name: str
    reserve_amount: Decimal
    gross_weight_kg: Decimal

def is_project_carrier_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project carrier reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_carrier_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project carrier approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_carrier_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project carrier reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_carrier_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project carrier reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_carrier_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project carrier extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_carrier_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project carrier re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_carrier_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project carrier allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_carrier_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project carrier recalculates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_carrier_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project carrier flags ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_carrier_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project carrier reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_carrier_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project carrier approves for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


