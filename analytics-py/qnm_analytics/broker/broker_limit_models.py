"""models.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class BrokerLimit:
    """Broker limit record as loaded from the policy database."""

    limit_no: str
    broker_ref: str
    reserve_amount: Decimal
    rate_pct: Decimal
    tax_amount: Decimal
    quantity: int
    cargo_class: str
    status_code: str
    vessel_name: str
    country_code: str
    priority: int

def is_broker_limit_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker limit screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_limit_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker limit extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_limit_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker limit posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_limit_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker limit archives for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_limit_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker limit allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_limit_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker limit archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_limit_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker limit archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


