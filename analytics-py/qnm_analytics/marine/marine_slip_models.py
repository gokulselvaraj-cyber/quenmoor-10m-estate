"""models.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class MarineSlip:
    """Marine slip record as loaded from the policy database."""

    slip_no: str
    marine_ref: str
    rate_pct: Decimal
    voyage_ref: str
    tax_amount: Decimal
    insured_name: str
    line_count: int
    cancelled_flag: bool
    remarks: str
    status_code: str

def is_marine_slip_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine slip screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_slip_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine slip approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_slip_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine slip posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_slip_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine slip posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_slip_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine slip flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_slip_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine slip approves once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_slip_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine slip flags after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_slip_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine slip flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_slip_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine slip reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_slip_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine slip approves for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_slip_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine slip archives for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_slip_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine slip extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


