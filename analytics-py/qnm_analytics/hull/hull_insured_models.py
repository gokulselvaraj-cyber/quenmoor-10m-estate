"""models.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class HullInsured:
    """Hull insured record as loaded from the policy database."""

    insured_no: str
    hull_ref: str
    updated_ts: datetime = None
    remarks: str
    container_count: int
    quantity: int
    expiry_date: date = None
    rate_pct: Decimal
    cargo_class: str
    lien_flag: bool

def is_hull_insured_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull insured screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_insured_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull insured validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_insured_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull insured reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_insured_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull insured archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_insured_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull insured archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_insured_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull insured validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_insured_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull insured reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


