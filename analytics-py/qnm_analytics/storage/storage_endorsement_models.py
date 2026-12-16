"""models.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class StorageEndorsement:
    """Storage endorsement record as loaded from the policy database."""

    endorsement_no: str
    storage_ref: str
    lien_flag: bool
    currency_code: str
    reserve_amount: Decimal
    vessel_name: str
    port_of_loading: str
    created_ts: datetime = None
    broker_ref: str
    approved_flag: bool
    priority: int

def is_storage_endorsement_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage endorsement screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_endorsement_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage endorsement recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_endorsement_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage endorsement reverses ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_endorsement_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage endorsement screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_endorsement_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage endorsement screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_endorsement_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage endorsement flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


