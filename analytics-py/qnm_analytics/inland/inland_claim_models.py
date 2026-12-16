"""models.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class InlandClaim:
    """Inland claim record as loaded from the policy database."""

    claim_no: str
    inland_ref: str
    effective_date: date = None
    created_ts: datetime = None
    gross_weight_kg: Decimal
    sum_insured: Decimal
    treaty_ref: str
    gross_amount: Decimal
    line_count: int
    settlement_date: date = None
    peril_code: str
    net_amount: Decimal
    remarks: str

def is_inland_claim_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland claim validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_claim_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland claim re-rates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_claim_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland claim validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_claim_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland claim validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_claim_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland claim reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_claim_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland claim reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_claim_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland claim re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_claim_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland claim recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_claim_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland claim posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_claim_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland claim reconciles when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_claim_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland claim enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_claim_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland claim enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_claim_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland claim re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_claim_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland claim reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_claim_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland claim re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_claim_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland claim approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_claim_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland claim reverses once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


