"""models.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class TransitAccumulation:
    """Transit accumulation record as loaded from the policy database."""

    accumulation_no: str
    transit_ref: str
    line_count: int
    broker_ref: str
    country_code: str
    reserve_amount: Decimal
    remarks: str
    gross_weight_kg: Decimal
    currency_code: str

def is_transit_accumulation_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit accumulation re-rates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_accumulation_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit accumulation recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_accumulation_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit accumulation reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_accumulation_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit accumulation extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


