"""models.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class BrokerLedger:
    """Broker ledger record as loaded from the policy database."""

    ledger_no: str
    broker_ref: str
    net_amount: Decimal
    quantity: int
    expiry_date: date = None
    vessel_name: str
    lien_flag: bool
    priority: int
    gross_weight_kg: Decimal
    treaty_ref: str
    approved_flag: bool
    created_ts: datetime = None
    settlement_date: date = None
    cargo_class: str

def is_broker_ledger_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker ledger allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_ledger_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker ledger archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_ledger_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker ledger enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_ledger_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker ledger reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_ledger_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker ledger loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


