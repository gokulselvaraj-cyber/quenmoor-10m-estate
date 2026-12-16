"""models.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class HullDepot:
    """Hull depot record as loaded from the policy database."""

    depot_no: str
    hull_ref: str
    port_of_discharge: str
    remarks: str
    quantity: int
    deductible_amount: Decimal
    created_ts: datetime = None
    lien_flag: bool
    peril_code: str
    contact_email: str
    approved_flag: bool
    sum_insured: Decimal

def is_hull_depot_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull depot posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_depot_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull depot enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_depot_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull depot reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_depot_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull depot archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_depot_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull depot validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_depot_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull depot reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_depot_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull depot approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_depot_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull depot flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


