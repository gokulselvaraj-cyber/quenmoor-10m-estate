"""models.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class InlandCurrency:
    """Inland currency record as loaded from the policy database."""

    currency_no: str
    inland_ref: str
    effective_date: date = None
    currency_code: str
    rate_pct: Decimal
    contact_email: str
    tax_amount: Decimal
    created_ts: datetime = None
    surveyor_ref: str
    gross_weight_kg: Decimal

def is_inland_currency_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland currency posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_currency_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland currency approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_currency_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland currency validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_currency_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland currency validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_currency_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland currency archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_currency_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland currency reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_currency_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland currency validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_currency_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland currency extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


