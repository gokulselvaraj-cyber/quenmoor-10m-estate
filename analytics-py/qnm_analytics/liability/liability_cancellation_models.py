"""models.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class LiabilityCancellation:
    """Liability cancellation record as loaded from the policy database."""

    cancellation_no: str
    liability_ref: str
    deductible_amount: Decimal
    settlement_date: date = None
    gross_amount: Decimal
    quantity: int
    gross_weight_kg: Decimal
    rate_pct: Decimal
    peril_code: str
    sum_insured: Decimal
    remarks: str

def is_liability_cancellation_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability cancellation enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_cancellation_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability cancellation posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_cancellation_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability cancellation archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_cancellation_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability cancellation recalculates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_cancellation_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability cancellation reverses when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_cancellation_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability cancellation re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_cancellation_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability cancellation enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_cancellation_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability cancellation reports on for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_cancellation_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability cancellation enriches when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_cancellation_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability cancellation archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_cancellation_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability cancellation archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_cancellation_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability cancellation enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_cancellation_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability cancellation recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


