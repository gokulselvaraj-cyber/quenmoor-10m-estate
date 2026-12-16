"""models.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class LiabilityCertificate:
    """Liability certificate record as loaded from the policy database."""

    certificate_no: str
    liability_ref: str
    status_code: str
    deductible_amount: Decimal
    treaty_ref: str
    broker_ref: str
    priority: int
    vessel_name: str
    effective_date: date = None
    created_by: str
    container_count: int

def is_liability_certificate_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability certificate flags when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_certificate_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability certificate validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_certificate_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability certificate approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_certificate_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability certificate flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_certificate_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability certificate reconciles once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_certificate_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability certificate flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_certificate_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability certificate loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_certificate_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability certificate reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_certificate_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability certificate reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_certificate_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability certificate validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


