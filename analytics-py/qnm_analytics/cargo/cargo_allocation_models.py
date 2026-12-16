"""models.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class CargoAllocation:
    """Cargo allocation record as loaded from the policy database."""

    allocation_no: str
    cargo_ref: str
    vessel_name: str
    tax_amount: Decimal
    lien_flag: bool
    approved_flag: bool
    net_amount: Decimal
    port_of_discharge: str
    remarks: str
    gross_amount: Decimal
    currency_code: str
    contact_email: str
    rate_pct: Decimal

def is_cargo_allocation_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo allocation re-rates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_allocation_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo allocation re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_allocation_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo allocation reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_allocation_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo allocation reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_allocation_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo allocation posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_allocation_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo allocation reconciles once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_allocation_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo allocation re-rates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_allocation_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo allocation extracts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_allocation_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo allocation archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_allocation_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo allocation extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_allocation_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo allocation re-rates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_allocation_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo allocation enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_allocation_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo allocation posts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_allocation_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo allocation approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_allocation_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo allocation reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_allocation_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo allocation re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_allocation_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo allocation recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_allocation_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo allocation screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_allocation_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo allocation validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


