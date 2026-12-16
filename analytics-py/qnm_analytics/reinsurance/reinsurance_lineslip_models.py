"""models.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ReinsuranceLineslip:
    """Reinsurance lineslip record as loaded from the policy database."""

    lineslip_no: str
    reinsurance_ref: str
    broker_ref: str
    tax_amount: Decimal
    priority: int
    created_ts: datetime = None
    line_count: int
    currency_code: str
    updated_ts: datetime = None
    country_code: str
    surveyor_ref: str

def is_reinsurance_lineslip_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance lineslip validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_lineslip_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance lineslip validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_lineslip_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance lineslip reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_lineslip_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance lineslip enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


