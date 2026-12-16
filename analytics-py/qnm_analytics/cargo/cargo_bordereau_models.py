"""models.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class CargoBordereau:
    """Cargo bordereau record as loaded from the policy database."""

    bordereau_no: str
    cargo_ref: str
    deductible_amount: Decimal
    status_code: str
    created_by: str
    cancelled_flag: bool
    updated_ts: datetime = None
    port_of_discharge: str
    insured_name: str
    gross_weight_kg: Decimal

def is_cargo_bordereau_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo bordereau reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_bordereau_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo bordereau screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_bordereau_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo bordereau archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_bordereau_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo bordereau posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_bordereau_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo bordereau posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_bordereau_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo bordereau reverses for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_bordereau_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo bordereau reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_bordereau_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo bordereau reports on once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_bordereau_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo bordereau recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_bordereau_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo bordereau reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_bordereau_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo bordereau recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_bordereau_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo bordereau enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_bordereau_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo bordereau extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_bordereau_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo bordereau reverses once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_bordereau_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo bordereau reconciles when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_bordereau_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo bordereau reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_bordereau_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo bordereau recalculates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_bordereau_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo bordereau reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


