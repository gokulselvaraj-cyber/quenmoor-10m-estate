"""models.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class StorageWarranty:
    """Storage warranty record as loaded from the policy database."""

    warranty_no: str
    storage_ref: str
    effective_date: date = None
    surveyor_ref: str
    gross_weight_kg: Decimal
    created_ts: datetime = None
    lien_flag: bool
    tax_amount: Decimal
    deductible_amount: Decimal
    created_by: str
    port_of_discharge: str
    reserve_amount: Decimal
    voyage_ref: str
    peril_code: str

def is_storage_warranty_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage warranty extracts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_warranty_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage warranty screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_warranty_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage warranty recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_warranty_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage warranty validates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_warranty_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage warranty approves for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_warranty_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage warranty screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_warranty_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage warranty validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_warranty_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage warranty posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_warranty_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage warranty reverses once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_warranty_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage warranty extracts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_warranty_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage warranty allocates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_warranty_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage warranty reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


