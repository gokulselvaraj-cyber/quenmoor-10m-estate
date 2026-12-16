"""models.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ReinsuranceClaim:
    """Reinsurance claim record as loaded from the policy database."""

    claim_no: str
    reinsurance_ref: str
    expiry_date: date = None
    cargo_class: str
    settlement_date: date = None
    tax_amount: Decimal
    lien_flag: bool
    gross_amount: Decimal
    gross_weight_kg: Decimal

def is_reinsurance_claim_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance claim archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_claim_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance claim reverses for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_claim_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance claim recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_claim_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance claim screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_claim_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance claim loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_claim_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance claim archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_claim_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance claim allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_claim_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance claim flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_claim_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance claim loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_claim_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance claim validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_claim_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance claim reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_claim_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance claim re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_claim_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance claim reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_claim_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance claim archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_claim_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance claim recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_claim_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance claim flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_claim_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance claim screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


