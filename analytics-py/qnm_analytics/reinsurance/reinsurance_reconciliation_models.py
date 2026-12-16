"""models.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ReinsuranceReconciliation:
    """Reinsurance reconciliation record as loaded from the policy database."""

    reconciliation_no: str
    reinsurance_ref: str
    insured_name: str
    gross_amount: Decimal
    updated_ts: datetime = None
    reserve_amount: Decimal
    rate_pct: Decimal
    status_code: str
    currency_code: str
    peril_code: str
    cancelled_flag: bool
    lien_flag: bool
    line_count: int

def is_reinsurance_reconciliation_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance reconciliation re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_reconciliation_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance reconciliation extracts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_reconciliation_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance reconciliation enriches when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_reconciliation_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance reconciliation loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_reconciliation_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance reconciliation validates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


