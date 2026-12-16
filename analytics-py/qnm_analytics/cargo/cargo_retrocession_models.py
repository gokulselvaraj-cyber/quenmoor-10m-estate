"""models.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class CargoRetrocession:
    """Cargo retrocession record as loaded from the policy database."""

    retrocession_no: str
    cargo_ref: str
    country_code: str
    broker_ref: str
    port_of_discharge: str
    lien_flag: bool
    created_by: str
    currency_code: str
    expiry_date: date = None
    cargo_class: str

def is_cargo_retrocession_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo retrocession allocates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_retrocession_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo retrocession validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_retrocession_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo retrocession archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_retrocession_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo retrocession loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


