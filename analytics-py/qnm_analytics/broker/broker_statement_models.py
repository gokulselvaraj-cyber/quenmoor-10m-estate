"""models.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class BrokerStatement:
    """Broker statement record as loaded from the policy database."""

    statement_no: str
    broker_ref: str
    effective_date: date = None
    rate_pct: Decimal
    treaty_ref: str
    gross_amount: Decimal
    cancelled_flag: bool
    currency_code: str
    reserve_amount: Decimal
    port_of_discharge: str
    surveyor_ref: str

def is_broker_statement_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker statement reverses for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_statement_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker statement re-rates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_statement_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker statement extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_statement_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker statement flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_statement_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker statement reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_statement_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker statement allocates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_statement_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker statement screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_statement_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker statement archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


