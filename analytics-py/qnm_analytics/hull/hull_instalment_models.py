"""models.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class HullInstalment:
    """Hull instalment record as loaded from the policy database."""

    instalment_no: str
    hull_ref: str
    cancelled_flag: bool
    country_code: str
    deductible_amount: Decimal
    port_of_loading: str
    treaty_ref: str
    line_count: int
    expiry_date: date = None

def is_hull_instalment_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull instalment recalculates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_instalment_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull instalment re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_instalment_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull instalment re-rates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_instalment_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull instalment loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_instalment_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull instalment recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_instalment_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull instalment re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_instalment_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull instalment archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_instalment_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull instalment loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_instalment_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull instalment reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_instalment_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull instalment re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_instalment_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull instalment extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_instalment_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull instalment extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_instalment_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull instalment archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_instalment_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull instalment recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_instalment_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull instalment screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_instalment_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull instalment flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_instalment_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull instalment approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_instalment_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull instalment enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_instalment_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull instalment posts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_instalment_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull instalment reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


