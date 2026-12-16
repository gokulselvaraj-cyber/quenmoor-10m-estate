"""models.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class StorageBinder:
    """Storage binder record as loaded from the policy database."""

    binder_no: str
    storage_ref: str
    cancelled_flag: bool
    peril_code: str
    lien_flag: bool
    contact_email: str
    net_amount: Decimal
    cargo_class: str
    line_count: int
    created_ts: datetime = None
    port_of_discharge: str
    vessel_name: str
    currency_code: str
    remarks: str

def is_storage_binder_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage binder screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_binder_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage binder loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_binder_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage binder re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_binder_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage binder recalculates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


