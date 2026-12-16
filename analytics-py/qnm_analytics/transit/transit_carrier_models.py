"""models.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class TransitCarrier:
    """Transit carrier record as loaded from the policy database."""

    carrier_no: str
    transit_ref: str
    status_code: str
    contact_email: str
    priority: int
    created_ts: datetime = None
    insured_name: str
    country_code: str
    settlement_date: date = None
    voyage_ref: str
    rate_pct: Decimal
    tax_amount: Decimal
    remarks: str

def is_transit_carrier_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit carrier approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_carrier_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit carrier enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_carrier_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit carrier reconciles once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_carrier_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit carrier re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_carrier_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit carrier posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


