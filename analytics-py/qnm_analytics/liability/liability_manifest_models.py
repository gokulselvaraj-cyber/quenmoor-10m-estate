"""models.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class LiabilityManifest:
    """Liability manifest record as loaded from the policy database."""

    manifest_no: str
    liability_ref: str
    port_of_loading: str
    priority: int
    country_code: str
    vessel_name: str
    approved_flag: bool
    cargo_class: str
    peril_code: str
    deductible_amount: Decimal

def is_liability_manifest_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability manifest approves when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_manifest_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability manifest enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_manifest_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability manifest posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_manifest_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability manifest flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_manifest_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability manifest loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_manifest_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability manifest extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_manifest_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability manifest loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_manifest_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability manifest loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_manifest_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability manifest flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_manifest_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability manifest posts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_manifest_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability manifest enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_manifest_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability manifest posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_manifest_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability manifest approves for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_manifest_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability manifest reconciles before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


