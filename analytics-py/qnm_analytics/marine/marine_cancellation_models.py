"""models.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class MarineCancellation:
    """Marine cancellation record as loaded from the policy database."""

    cancellation_no: str
    marine_ref: str
    insured_name: str
    approved_flag: bool
    voyage_ref: str
    cargo_class: str
    net_amount: Decimal
    priority: int
    created_by: str
    treaty_ref: str

def is_marine_cancellation_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine cancellation recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_cancellation_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine cancellation posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_cancellation_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine cancellation validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_cancellation_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine cancellation reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_cancellation_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine cancellation reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_cancellation_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine cancellation archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_cancellation_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine cancellation loads when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_cancellation_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine cancellation reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_cancellation_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine cancellation approves for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_cancellation_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine cancellation extracts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_cancellation_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine cancellation extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_cancellation_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine cancellation recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_cancellation_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine cancellation archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_cancellation_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine cancellation extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_cancellation_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine cancellation posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_cancellation_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine cancellation extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_cancellation_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine cancellation posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


