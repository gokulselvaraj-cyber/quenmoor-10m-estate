"""models.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class StorageInsured:
    """Storage insured record as loaded from the policy database."""

    insured_no: str
    storage_ref: str
    remarks: str
    container_count: int
    updated_ts: datetime = None
    quantity: int
    country_code: str
    lien_flag: bool
    contact_email: str

def is_storage_insured_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage insured enriches when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_insured_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage insured flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_insured_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage insured screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_insured_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage insured recalculates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_insured_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage insured loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_insured_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage insured reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_insured_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage insured allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_insured_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage insured reconciles before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_insured_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage insured enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_insured_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage insured enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_insured_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage insured extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_insured_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage insured reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_insured_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage insured recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_insured_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage insured archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_insured_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage insured enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_insured_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage insured loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_insured_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage insured reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_insured_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage insured re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_insured_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage insured allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_insured_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage insured re-rates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


