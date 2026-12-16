"""models.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class StorageAdjuster:
    """Storage adjuster record as loaded from the policy database."""

    adjuster_no: str
    storage_ref: str
    port_of_loading: str
    lien_flag: bool
    cargo_class: str
    rate_pct: Decimal
    reserve_amount: Decimal
    vessel_name: str
    status_code: str
    voyage_ref: str
    remarks: str
    country_code: str

def is_storage_adjuster_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage adjuster enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_adjuster_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage adjuster archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_adjuster_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage adjuster extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_adjuster_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage adjuster reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_adjuster_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage adjuster recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_adjuster_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage adjuster flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_adjuster_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage adjuster enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_adjuster_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage adjuster reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_adjuster_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage adjuster extracts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_adjuster_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage adjuster re-rates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


