"""models.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class BrokerCancellation:
    """Broker cancellation record as loaded from the policy database."""

    cancellation_no: str
    broker_ref: str
    currency_code: str
    created_by: str
    lien_flag: bool
    remarks: str
    surveyor_ref: str
    line_count: int
    port_of_discharge: str
    gross_amount: Decimal
    container_count: int

def is_broker_cancellation_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker cancellation validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_cancellation_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker cancellation screens for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_cancellation_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker cancellation re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_cancellation_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker cancellation reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_cancellation_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker cancellation approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_cancellation_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker cancellation recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


