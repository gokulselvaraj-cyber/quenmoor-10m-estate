"""models.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class TransitPort:
    """Transit port record as loaded from the policy database."""

    port_no: str
    transit_ref: str
    cargo_class: str
    currency_code: str
    sum_insured: Decimal
    quantity: int
    priority: int
    net_amount: Decimal
    deductible_amount: Decimal
    gross_weight_kg: Decimal
    approved_flag: bool

def is_transit_port_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit port reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_port_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit port archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_port_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit port validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_port_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit port flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_port_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit port recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_port_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit port reverses ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_port_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit port validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_port_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit port enriches when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_port_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit port posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_port_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit port reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_port_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit port validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_port_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit port loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_port_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit port reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_port_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit port approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_port_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit port allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_port_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit port re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_port_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit port validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


