"""models.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class CargoLineslip:
    """Cargo lineslip record as loaded from the policy database."""

    lineslip_no: str
    cargo_ref: str
    net_amount: Decimal
    quantity: int
    gross_amount: Decimal
    created_by: str
    tax_amount: Decimal
    treaty_ref: str
    remarks: str
    settlement_date: date = None

def is_cargo_lineslip_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo lineslip archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_lineslip_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo lineslip reports on for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_lineslip_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo lineslip reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_lineslip_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo lineslip recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_lineslip_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo lineslip loads for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_lineslip_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo lineslip re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_lineslip_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo lineslip allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_lineslip_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo lineslip screens for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_lineslip_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo lineslip approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_lineslip_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo lineslip recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_lineslip_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo lineslip loads when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_lineslip_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo lineslip re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


