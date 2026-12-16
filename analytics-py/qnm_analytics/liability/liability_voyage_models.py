"""models.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class LiabilityVoyage:
    """Liability voyage record as loaded from the policy database."""

    voyage_no: str
    liability_ref: str
    created_by: str
    container_count: int
    line_count: int
    deductible_amount: Decimal
    currency_code: str
    broker_ref: str
    settlement_date: date = None
    updated_ts: datetime = None

def is_liability_voyage_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability voyage reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_voyage_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability voyage enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_voyage_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability voyage approves when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_voyage_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability voyage flags for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_voyage_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability voyage extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_voyage_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability voyage approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_voyage_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability voyage archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_voyage_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability voyage allocates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_voyage_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability voyage archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_voyage_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability voyage reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_voyage_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability voyage screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


