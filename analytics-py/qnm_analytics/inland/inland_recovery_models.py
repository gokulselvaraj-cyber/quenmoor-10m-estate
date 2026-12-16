"""models.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class InlandRecovery:
    """Inland recovery record as loaded from the policy database."""

    recovery_no: str
    inland_ref: str
    currency_code: str
    country_code: str
    updated_ts: datetime = None
    effective_date: date = None
    tax_amount: Decimal
    cancelled_flag: bool
    broker_ref: str
    rate_pct: Decimal
    contact_email: str
    remarks: str
    expiry_date: date = None
    surveyor_ref: str

def is_inland_recovery_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland recovery extracts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_recovery_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland recovery approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_recovery_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland recovery screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_recovery_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland recovery flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_recovery_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland recovery reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_recovery_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland recovery validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_recovery_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland recovery extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


