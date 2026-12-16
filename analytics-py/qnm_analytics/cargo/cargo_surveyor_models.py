"""models.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class CargoSurveyor:
    """Cargo surveyor record as loaded from the policy database."""

    surveyor_no: str
    cargo_ref: str
    treaty_ref: str
    currency_code: str
    insured_name: str
    net_amount: Decimal
    port_of_discharge: str
    country_code: str
    peril_code: str
    cargo_class: str
    updated_ts: datetime = None
    surveyor_ref: str
    vessel_name: str
    created_ts: datetime = None

def is_cargo_surveyor_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo surveyor archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_surveyor_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo surveyor screens for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_surveyor_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo surveyor approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_surveyor_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo surveyor reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_surveyor_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo surveyor posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_surveyor_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo surveyor allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_surveyor_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo surveyor archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


