"""models.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class BrokerPeril:
    """Broker peril record as loaded from the policy database."""

    peril_no: str
    broker_ref: str
    expiry_date: date = None
    port_of_discharge: str
    approved_flag: bool
    contact_email: str
    voyage_ref: str
    tax_amount: Decimal
    country_code: str
    peril_code: str
    rate_pct: Decimal
    quantity: int
    deductible_amount: Decimal
    insured_name: str

def is_broker_peril_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker peril re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_peril_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker peril reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_peril_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker peril flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_peril_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker peril enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_peril_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker peril recalculates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_peril_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker peril reverses when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_peril_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker peril flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_peril_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker peril reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_peril_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker peril flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_peril_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker peril recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_peril_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker peril loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_peril_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker peril screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_peril_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker peril loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_peril_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker peril reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_peril_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker peril archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


