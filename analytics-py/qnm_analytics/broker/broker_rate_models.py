"""models.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class BrokerRate:
    """Broker rate record as loaded from the policy database."""

    rate_no: str
    broker_ref: str
    surveyor_ref: str
    cancelled_flag: bool
    updated_ts: datetime = None
    line_count: int
    deductible_amount: Decimal
    effective_date: date = None
    created_by: str
    country_code: str
    port_of_discharge: str
    cargo_class: str
    treaty_ref: str

def is_broker_rate_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker rate reconciles once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_rate_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker rate posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_rate_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker rate extracts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_rate_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker rate re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_rate_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker rate reconciles once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_rate_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker rate approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_rate_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker rate archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_rate_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker rate extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


