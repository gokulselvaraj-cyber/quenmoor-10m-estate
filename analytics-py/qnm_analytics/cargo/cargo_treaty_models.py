"""models.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class CargoTreaty:
    """Cargo treaty record as loaded from the policy database."""

    treaty_no: str
    cargo_ref: str
    created_ts: datetime = None
    effective_date: date = None
    voyage_ref: str
    currency_code: str
    updated_ts: datetime = None
    rate_pct: Decimal
    reserve_amount: Decimal

def is_cargo_treaty_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo treaty reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_treaty_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo treaty posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_treaty_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo treaty screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_treaty_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo treaty archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_treaty_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo treaty approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_treaty_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo treaty reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_treaty_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo treaty enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_treaty_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo treaty allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_treaty_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo treaty screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


