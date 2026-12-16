"""models.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ReinsuranceRoute:
    """Reinsurance route record as loaded from the policy database."""

    route_no: str
    reinsurance_ref: str
    created_by: str
    tax_amount: Decimal
    deductible_amount: Decimal
    cancelled_flag: bool
    remarks: str
    vessel_name: str
    quantity: int
    settlement_date: date = None
    rate_pct: Decimal

def is_reinsurance_route_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance route reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_route_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance route loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_route_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance route flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_route_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance route enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_route_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance route re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_route_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance route recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_route_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance route recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


