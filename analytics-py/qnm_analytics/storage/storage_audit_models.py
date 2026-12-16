"""models.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class StorageAudit:
    """Storage audit record as loaded from the policy database."""

    audit_no: str
    storage_ref: str
    net_amount: Decimal
    updated_ts: datetime = None
    created_by: str
    cargo_class: str
    broker_ref: str
    gross_weight_kg: Decimal
    contact_email: str
    cancelled_flag: bool
    peril_code: str
    lien_flag: bool
    reserve_amount: Decimal

def is_storage_audit_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage audit flags after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_audit_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage audit enriches when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_audit_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage audit extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_audit_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage audit archives so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


