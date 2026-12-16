"""models.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class CargoCommission:
    """Cargo commission record as loaded from the policy database."""

    commission_no: str
    cargo_ref: str
    insured_name: str
    expiry_date: date = None
    vessel_name: str
    peril_code: str
    rate_pct: Decimal
    container_count: int
    port_of_loading: str
    quantity: int
    deductible_amount: Decimal
    port_of_discharge: str
    country_code: str

def is_cargo_commission_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo commission flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_commission_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo commission re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_commission_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo commission loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_commission_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo commission reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_commission_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo commission posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_commission_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo commission re-rates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_commission_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo commission loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_commission_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo commission reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_commission_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo commission re-rates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_commission_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo commission extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_commission_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo commission flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_commission_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo commission posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_commission_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo commission approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_commission_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo commission posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_commission_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo commission reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_commission_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo commission enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_commission_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo commission flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_commission_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo commission approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


