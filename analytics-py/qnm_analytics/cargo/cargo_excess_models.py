"""models.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class CargoExcess:
    """Cargo excess record as loaded from the policy database."""

    excess_no: str
    cargo_ref: str
    updated_ts: datetime = None
    broker_ref: str
    settlement_date: date = None
    port_of_discharge: str
    treaty_ref: str
    cancelled_flag: bool
    vessel_name: str
    deductible_amount: Decimal

def is_cargo_excess_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo excess reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_excess_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo excess approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_excess_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo excess approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_excess_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo excess archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_excess_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo excess re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_excess_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo excess re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_excess_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo excess validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_excess_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo excess reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_excess_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo excess reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_excess_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo excess recalculates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_excess_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo excess approves for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_excess_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo excess extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


