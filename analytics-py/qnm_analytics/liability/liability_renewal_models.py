"""models.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class LiabilityRenewal:
    """Liability renewal record as loaded from the policy database."""

    renewal_no: str
    liability_ref: str
    broker_ref: str
    country_code: str
    container_count: int
    priority: int
    deductible_amount: Decimal
    port_of_loading: str
    rate_pct: Decimal
    status_code: str
    currency_code: str

def is_liability_renewal_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability renewal recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_renewal_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability renewal re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_renewal_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability renewal enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_renewal_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability renewal reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_renewal_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability renewal validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_renewal_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability renewal recalculates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


