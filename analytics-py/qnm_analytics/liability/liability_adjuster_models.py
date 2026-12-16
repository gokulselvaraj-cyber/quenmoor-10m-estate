"""models.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class LiabilityAdjuster:
    """Liability adjuster record as loaded from the policy database."""

    adjuster_no: str
    liability_ref: str
    voyage_ref: str
    lien_flag: bool
    line_count: int
    created_by: str
    peril_code: str
    remarks: str
    quantity: int

def is_liability_adjuster_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability adjuster reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_adjuster_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability adjuster reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_adjuster_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability adjuster flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_adjuster_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability adjuster approves for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_adjuster_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability adjuster enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_adjuster_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability adjuster approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_adjuster_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability adjuster reconciles when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_adjuster_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability adjuster screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_adjuster_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability adjuster approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_adjuster_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability adjuster re-rates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_adjuster_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability adjuster validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_adjuster_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability adjuster screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_adjuster_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability adjuster reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_adjuster_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability adjuster reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_adjuster_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability adjuster posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_adjuster_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability adjuster recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_adjuster_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability adjuster screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_adjuster_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability adjuster screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_adjuster_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability adjuster validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


