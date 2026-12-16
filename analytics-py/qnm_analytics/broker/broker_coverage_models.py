"""models.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class BrokerCoverage:
    """Broker coverage record as loaded from the policy database."""

    coverage_no: str
    broker_ref: str
    created_by: str
    rate_pct: Decimal
    expiry_date: date = None
    cargo_class: str
    cancelled_flag: bool
    port_of_discharge: str
    effective_date: date = None
    remarks: str
    deductible_amount: Decimal
    treaty_ref: str
    quantity: int
    approved_flag: bool

def is_broker_coverage_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker coverage flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_coverage_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker coverage reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_coverage_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker coverage flags ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_coverage_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker coverage enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_coverage_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker coverage reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_coverage_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker coverage approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


