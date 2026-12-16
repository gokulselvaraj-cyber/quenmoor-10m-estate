"""models.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class StorageExcess:
    """Storage excess record as loaded from the policy database."""

    excess_no: str
    storage_ref: str
    line_count: int
    created_by: str
    port_of_discharge: str
    insured_name: str
    settlement_date: date = None
    broker_ref: str
    treaty_ref: str
    currency_code: str

def is_storage_excess_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage excess validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_excess_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage excess reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_excess_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage excess screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_excess_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage excess approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_excess_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage excess recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_excess_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage excess flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_excess_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage excess validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_excess_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage excess reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_excess_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage excess posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_excess_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage excess approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_excess_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage excess validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_excess_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage excess enriches when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_excess_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage excess flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_excess_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage excess archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


