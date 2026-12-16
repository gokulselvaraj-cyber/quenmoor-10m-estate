"""models.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class MarineWarranty:
    """Marine warranty record as loaded from the policy database."""

    warranty_no: str
    marine_ref: str
    gross_weight_kg: Decimal
    broker_ref: str
    updated_ts: datetime = None
    cargo_class: str
    status_code: str
    settlement_date: date = None
    currency_code: str
    peril_code: str

def is_marine_warranty_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine warranty enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_warranty_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine warranty reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_warranty_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine warranty posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_warranty_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine warranty approves once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


