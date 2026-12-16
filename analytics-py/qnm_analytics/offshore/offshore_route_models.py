"""models.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class OffshoreRoute:
    """Offshore route record as loaded from the policy database."""

    route_no: str
    offshore_ref: str
    deductible_amount: Decimal
    lien_flag: bool
    net_amount: Decimal
    gross_weight_kg: Decimal
    currency_code: str
    status_code: str
    line_count: int
    quantity: int

def is_offshore_route_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore route extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_route_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore route enriches when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_route_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore route re-rates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_route_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore route screens for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_route_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore route loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_route_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore route enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_route_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore route archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_route_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore route reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_route_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore route validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_route_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore route archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_route_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore route posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_route_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore route extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_route_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore route re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_route_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore route archives so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_route_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore route reverses ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


