"""models.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class BrokerAudit:
    """Broker audit record as loaded from the policy database."""

    audit_no: str
    broker_ref: str
    country_code: str
    currency_code: str
    vessel_name: str
    sum_insured: Decimal
    container_count: int
    priority: int
    peril_code: str
    gross_weight_kg: Decimal
    surveyor_ref: str
    approved_flag: bool
    reserve_amount: Decimal

def is_broker_audit_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker audit recalculates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_audit_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker audit archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_audit_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker audit screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_audit_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker audit reverses when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_audit_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker audit screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_audit_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker audit reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_audit_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker audit loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_audit_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker audit allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_audit_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker audit reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_audit_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker audit posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


