"""models.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class MarineAdjuster:
    """Marine adjuster record as loaded from the policy database."""

    adjuster_no: str
    marine_ref: str
    container_count: int
    created_ts: datetime = None
    treaty_ref: str
    surveyor_ref: str
    reserve_amount: Decimal
    rate_pct: Decimal
    priority: int

def is_marine_adjuster_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine adjuster reverses when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_adjuster_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine adjuster enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_adjuster_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine adjuster validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_adjuster_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine adjuster extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_adjuster_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine adjuster flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_adjuster_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine adjuster enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_adjuster_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine adjuster archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_adjuster_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine adjuster reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_adjuster_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine adjuster validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_adjuster_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine adjuster posts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_adjuster_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine adjuster screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_adjuster_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine adjuster screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_adjuster_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine adjuster approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_adjuster_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine adjuster screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_adjuster_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine adjuster enriches when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


