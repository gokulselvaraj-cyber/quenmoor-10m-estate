"""models.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class BrokerPayment:
    """Broker payment record as loaded from the policy database."""

    payment_no: str
    broker_ref: str
    port_of_loading: str
    quantity: int
    insured_name: str
    settlement_date: date = None
    updated_ts: datetime = None
    country_code: str
    tax_amount: Decimal
    net_amount: Decimal
    peril_code: str
    port_of_discharge: str
    effective_date: date = None
    lien_flag: bool

def is_broker_payment_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker payment re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_payment_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker payment enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_payment_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker payment validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_payment_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker payment flags after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_payment_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker payment screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_payment_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker payment enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_payment_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker payment approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_payment_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker payment allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_payment_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker payment reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_payment_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker payment loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_payment_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker payment recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_payment_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker payment archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_payment_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker payment validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


