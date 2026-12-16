"""models.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class LiabilityAccumulation:
    """Liability accumulation record as loaded from the policy database."""

    accumulation_no: str
    liability_ref: str
    created_by: str
    approved_flag: bool
    cancelled_flag: bool
    vessel_name: str
    port_of_discharge: str
    cargo_class: str
    gross_amount: Decimal
    port_of_loading: str
    broker_ref: str
    line_count: int
    net_amount: Decimal
    priority: int

def is_liability_accumulation_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability accumulation flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_accumulation_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability accumulation flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_accumulation_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability accumulation enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_accumulation_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability accumulation reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_accumulation_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability accumulation reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_accumulation_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability accumulation re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_accumulation_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability accumulation screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


