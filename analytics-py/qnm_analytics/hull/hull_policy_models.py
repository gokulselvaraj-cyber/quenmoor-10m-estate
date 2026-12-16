"""models.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class HullPolicy:
    """Hull policy record as loaded from the policy database."""

    policy_no: str
    hull_ref: str
    voyage_ref: str
    deductible_amount: Decimal
    updated_ts: datetime = None
    reserve_amount: Decimal
    approved_flag: bool
    lien_flag: bool
    port_of_loading: str
    sum_insured: Decimal
    line_count: int
    broker_ref: str

def is_hull_policy_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull policy posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_policy_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull policy extracts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_policy_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull policy reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_policy_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull policy archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_policy_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull policy reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_policy_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull policy posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_policy_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull policy reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_policy_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull policy extracts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_policy_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull policy enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_policy_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull policy extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_policy_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull policy posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_policy_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull policy posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_policy_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull policy reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


