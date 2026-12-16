"""models.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class StorageManifest:
    """Storage manifest record as loaded from the policy database."""

    manifest_no: str
    storage_ref: str
    cargo_class: str
    surveyor_ref: str
    remarks: str
    net_amount: Decimal
    country_code: str
    quantity: int
    created_by: str
    reserve_amount: Decimal
    gross_weight_kg: Decimal
    gross_amount: Decimal
    rate_pct: Decimal

def is_storage_manifest_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage manifest reverses when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_manifest_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage manifest recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_manifest_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage manifest archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_manifest_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage manifest validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_manifest_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage manifest posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_manifest_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage manifest flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_manifest_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage manifest reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_manifest_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage manifest screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


