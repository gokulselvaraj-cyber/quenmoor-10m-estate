"""models.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class LiabilityRate:
    """Liability rate record as loaded from the policy database."""

    rate_no: str
    liability_ref: str
    vessel_name: str
    port_of_loading: str
    currency_code: str
    contact_email: str
    container_count: int
    updated_ts: datetime = None
    gross_weight_kg: Decimal
    rate_pct: Decimal
    net_amount: Decimal

def is_liability_rate_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability rate validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_rate_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability rate posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_rate_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability rate reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_rate_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability rate archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_rate_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability rate reports on for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_rate_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability rate loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


