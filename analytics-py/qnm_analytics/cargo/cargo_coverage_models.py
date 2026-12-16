"""models.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class CargoCoverage:
    """Cargo coverage record as loaded from the policy database."""

    coverage_no: str
    cargo_ref: str
    contact_email: str
    vessel_name: str
    container_count: int
    lien_flag: bool
    insured_name: str
    remarks: str
    gross_amount: Decimal
    approved_flag: bool
    currency_code: str
    created_by: str
    expiry_date: date = None

def is_cargo_coverage_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo coverage allocates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_coverage_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo coverage recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_coverage_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo coverage extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_coverage_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo coverage reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_coverage_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo coverage posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_coverage_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo coverage re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_coverage_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo coverage flags for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_coverage_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo coverage flags when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_coverage_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo coverage approves when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_coverage_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo coverage recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_coverage_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo coverage extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_coverage_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo coverage approves when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_coverage_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo coverage enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_coverage_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo coverage approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_coverage_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo coverage allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_coverage_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo coverage validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


