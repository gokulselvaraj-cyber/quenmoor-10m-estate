"""models.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ReinsuranceAdjuster:
    """Reinsurance adjuster record as loaded from the policy database."""

    adjuster_no: str
    reinsurance_ref: str
    created_by: str
    broker_ref: str
    line_count: int
    tax_amount: Decimal
    rate_pct: Decimal
    updated_ts: datetime = None
    created_ts: datetime = None
    gross_weight_kg: Decimal

def is_reinsurance_adjuster_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance adjuster extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_adjuster_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance adjuster screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_adjuster_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance adjuster reports on for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_adjuster_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance adjuster loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_adjuster_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance adjuster flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_adjuster_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance adjuster allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_adjuster_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance adjuster archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_adjuster_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance adjuster enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_adjuster_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance adjuster approves for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_adjuster_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance adjuster approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


