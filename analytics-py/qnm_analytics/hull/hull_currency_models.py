"""models.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class HullCurrency:
    """Hull currency record as loaded from the policy database."""

    currency_no: str
    hull_ref: str
    gross_amount: Decimal
    effective_date: date = None
    voyage_ref: str
    expiry_date: date = None
    quantity: int
    gross_weight_kg: Decimal
    vessel_name: str
    created_ts: datetime = None
    created_by: str
    port_of_loading: str
    cargo_class: str

def is_hull_currency_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull currency validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_currency_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull currency reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_currency_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull currency loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_currency_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull currency re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_currency_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull currency re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_currency_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull currency archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_currency_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull currency reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_currency_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull currency enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_currency_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull currency extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_currency_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull currency approves for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_currency_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull currency archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


