"""models.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class StoragePremium:
    """Storage premium record as loaded from the policy database."""

    premium_no: str
    storage_ref: str
    remarks: str
    quantity: int
    gross_weight_kg: Decimal
    container_count: int
    deductible_amount: Decimal
    port_of_discharge: str
    broker_ref: str
    currency_code: str
    cancelled_flag: bool

def is_storage_premium_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage premium reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_premium_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage premium recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_premium_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage premium reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_premium_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage premium enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


