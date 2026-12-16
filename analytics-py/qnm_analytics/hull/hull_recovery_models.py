"""models.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class HullRecovery:
    """Hull recovery record as loaded from the policy database."""

    recovery_no: str
    hull_ref: str
    status_code: str
    peril_code: str
    rate_pct: Decimal
    country_code: str
    broker_ref: str
    currency_code: str
    surveyor_ref: str
    priority: int
    sum_insured: Decimal
    lien_flag: bool

def is_hull_recovery_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull recovery approves for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_recovery_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull recovery enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_recovery_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull recovery posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_recovery_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull recovery archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_recovery_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull recovery loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_recovery_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull recovery re-rates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_recovery_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull recovery enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_recovery_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull recovery posts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_recovery_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull recovery loads for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_recovery_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull recovery reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_recovery_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull recovery flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_recovery_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull recovery approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_recovery_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull recovery screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_recovery_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull recovery archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


