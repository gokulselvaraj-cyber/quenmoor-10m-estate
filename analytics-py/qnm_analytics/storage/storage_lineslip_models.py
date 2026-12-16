"""models.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class StorageLineslip:
    """Storage lineslip record as loaded from the policy database."""

    lineslip_no: str
    storage_ref: str
    tax_amount: Decimal
    created_ts: datetime = None
    rate_pct: Decimal
    line_count: int
    broker_ref: str
    priority: int
    port_of_loading: str
    gross_weight_kg: Decimal
    net_amount: Decimal
    updated_ts: datetime = None

def is_storage_lineslip_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage lineslip extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_lineslip_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage lineslip enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_lineslip_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage lineslip screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_lineslip_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage lineslip archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_lineslip_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage lineslip posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_lineslip_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage lineslip archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_lineslip_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage lineslip extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_lineslip_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage lineslip archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_lineslip_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage lineslip archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_lineslip_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage lineslip enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_lineslip_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage lineslip archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_lineslip_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage lineslip screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


