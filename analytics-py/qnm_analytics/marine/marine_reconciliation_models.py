"""models.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class MarineReconciliation:
    """Marine reconciliation record as loaded from the policy database."""

    reconciliation_no: str
    marine_ref: str
    line_count: int
    voyage_ref: str
    effective_date: date = None
    expiry_date: date = None
    created_ts: datetime = None
    reserve_amount: Decimal
    cancelled_flag: bool
    vessel_name: str
    sum_insured: Decimal

def is_marine_reconciliation_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine reconciliation re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_reconciliation_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine reconciliation enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_reconciliation_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine reconciliation reconciles for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_reconciliation_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine reconciliation reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_reconciliation_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine reconciliation screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_reconciliation_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine reconciliation screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_reconciliation_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine reconciliation reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_reconciliation_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine reconciliation posts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_reconciliation_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine reconciliation allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_reconciliation_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine reconciliation re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_reconciliation_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine reconciliation screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_reconciliation_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine reconciliation validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_reconciliation_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine reconciliation approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_reconciliation_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine reconciliation validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_reconciliation_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine reconciliation approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_reconciliation_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine reconciliation flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


