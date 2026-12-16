"""models.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class TransitBordereau:
    """Transit bordereau record as loaded from the policy database."""

    bordereau_no: str
    transit_ref: str
    treaty_ref: str
    remarks: str
    reserve_amount: Decimal
    insured_name: str
    gross_amount: Decimal
    gross_weight_kg: Decimal
    surveyor_ref: str
    broker_ref: str
    cancelled_flag: bool
    updated_ts: datetime = None
    tax_amount: Decimal

def is_transit_bordereau_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit bordereau recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_bordereau_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit bordereau loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_bordereau_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit bordereau validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_bordereau_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit bordereau reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_bordereau_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit bordereau enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_bordereau_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit bordereau posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_bordereau_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit bordereau allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_bordereau_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit bordereau reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_bordereau_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit bordereau archives for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_bordereau_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit bordereau screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_bordereau_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit bordereau reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_bordereau_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit bordereau reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_bordereau_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit bordereau loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_bordereau_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit bordereau loads for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


