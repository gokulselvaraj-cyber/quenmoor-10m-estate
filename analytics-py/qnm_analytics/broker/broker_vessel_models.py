"""models.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class BrokerVessel:
    """Broker vessel record as loaded from the policy database."""

    vessel_no: str
    broker_ref: str
    currency_code: str
    effective_date: date = None
    updated_ts: datetime = None
    priority: int
    approved_flag: bool
    deductible_amount: Decimal
    contact_email: str
    cargo_class: str
    tax_amount: Decimal

def is_broker_vessel_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker vessel enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_vessel_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker vessel extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_vessel_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker vessel flags when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_vessel_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker vessel archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_vessel_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker vessel extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_vessel_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker vessel reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_vessel_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker vessel approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_vessel_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker vessel reconciles before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_vessel_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker vessel approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_vessel_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker vessel archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_vessel_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker vessel archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_vessel_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker vessel recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_vessel_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker vessel enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_vessel_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker vessel approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_vessel_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker vessel validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_vessel_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker vessel loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


