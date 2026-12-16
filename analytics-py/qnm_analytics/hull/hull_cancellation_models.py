"""models.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class HullCancellation:
    """Hull cancellation record as loaded from the policy database."""

    cancellation_no: str
    hull_ref: str
    contact_email: str
    settlement_date: date = None
    port_of_discharge: str
    lien_flag: bool
    surveyor_ref: str
    priority: int
    tax_amount: Decimal
    created_by: str
    treaty_ref: str
    gross_weight_kg: Decimal
    approved_flag: bool
    rate_pct: Decimal

def is_hull_cancellation_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull cancellation reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_cancellation_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull cancellation validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_cancellation_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull cancellation reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_cancellation_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull cancellation screens for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_cancellation_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull cancellation re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_cancellation_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull cancellation flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_cancellation_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull cancellation reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_cancellation_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull cancellation reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_cancellation_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull cancellation posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_cancellation_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull cancellation extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_cancellation_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull cancellation allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_cancellation_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull cancellation approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


