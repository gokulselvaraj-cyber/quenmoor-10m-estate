"""models.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class BrokerWarranty:
    """Broker warranty record as loaded from the policy database."""

    warranty_no: str
    broker_ref: str
    insured_name: str
    container_count: int
    vessel_name: str
    sum_insured: Decimal
    port_of_discharge: str
    deductible_amount: Decimal
    cancelled_flag: bool
    contact_email: str
    approved_flag: bool
    voyage_ref: str

def is_broker_warranty_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker warranty screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_warranty_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker warranty allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_warranty_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker warranty validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_warranty_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker warranty allocates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_warranty_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker warranty reconciles for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_warranty_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker warranty flags ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_warranty_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker warranty recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_warranty_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker warranty loads for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_warranty_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker warranty reports on once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_warranty_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker warranty allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_warranty_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker warranty screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_warranty_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker warranty screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_warranty_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker warranty recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_warranty_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker warranty flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_warranty_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker warranty approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_warranty_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker warranty loads when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_warranty_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker warranty posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_warranty_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker warranty validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_warranty_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker warranty posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_warranty_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker warranty flags ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


