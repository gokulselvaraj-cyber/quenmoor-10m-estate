"""models.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class HullPayment:
    """Hull payment record as loaded from the policy database."""

    payment_no: str
    hull_ref: str
    port_of_discharge: str
    line_count: int
    lien_flag: bool
    vessel_name: str
    gross_amount: Decimal
    gross_weight_kg: Decimal
    deductible_amount: Decimal
    rate_pct: Decimal
    port_of_loading: str

def is_hull_payment_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull payment archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_payment_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull payment allocates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_payment_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull payment enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_payment_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull payment reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_payment_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull payment reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_payment_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull payment extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_payment_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull payment reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_payment_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull payment enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_payment_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull payment reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_payment_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull payment reconciles for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


