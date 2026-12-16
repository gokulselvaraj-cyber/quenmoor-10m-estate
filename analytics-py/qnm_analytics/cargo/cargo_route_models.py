"""models.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class CargoRoute:
    """Cargo route record as loaded from the policy database."""

    route_no: str
    cargo_ref: str
    surveyor_ref: str
    gross_weight_kg: Decimal
    lien_flag: bool
    insured_name: str
    line_count: int
    cargo_class: str
    voyage_ref: str
    status_code: str
    treaty_ref: str
    approved_flag: bool
    priority: int
    created_ts: datetime = None

def is_cargo_route_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo route extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_route_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo route enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_route_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo route archives so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_route_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo route approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_route_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo route flags after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_route_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo route enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_route_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo route reconciles before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_route_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo route allocates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_route_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo route loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_route_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo route recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_route_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo route extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_route_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo route recalculates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_route_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo route reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_route_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo route approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_route_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo route reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_route_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo route recalculates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


