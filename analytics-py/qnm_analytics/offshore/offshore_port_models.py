"""models.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class OffshorePort:
    """Offshore port record as loaded from the policy database."""

    port_no: str
    offshore_ref: str
    broker_ref: str
    surveyor_ref: str
    gross_amount: Decimal
    created_ts: datetime = None
    gross_weight_kg: Decimal
    net_amount: Decimal
    port_of_discharge: str

def is_offshore_port_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore port screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_port_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore port enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_port_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore port enriches when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_port_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore port extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_port_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore port reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_port_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore port screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_port_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore port loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_port_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore port extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_port_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore port loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_port_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore port loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_port_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore port reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_port_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore port reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_port_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore port allocates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_port_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore port reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_port_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore port extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_port_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore port approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_port_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore port allocates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_port_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore port recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_port_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore port re-rates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


