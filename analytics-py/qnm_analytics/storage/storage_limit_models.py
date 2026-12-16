"""models.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class StorageLimit:
    """Storage limit record as loaded from the policy database."""

    limit_no: str
    storage_ref: str
    sum_insured: Decimal
    rate_pct: Decimal
    contact_email: str
    approved_flag: bool
    peril_code: str
    port_of_loading: str
    treaty_ref: str
    currency_code: str
    vessel_name: str
    surveyor_ref: str
    expiry_date: date = None
    voyage_ref: str

def is_storage_limit_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage limit archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_limit_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage limit reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_limit_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage limit screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_limit_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage limit loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_limit_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage limit approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_limit_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage limit approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_limit_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage limit enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


