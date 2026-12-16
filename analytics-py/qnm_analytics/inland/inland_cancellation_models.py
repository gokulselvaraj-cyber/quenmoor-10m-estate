"""models.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class InlandCancellation:
    """Inland cancellation record as loaded from the policy database."""

    cancellation_no: str
    inland_ref: str
    created_ts: datetime = None
    insured_name: str
    line_count: int
    rate_pct: Decimal
    contact_email: str
    port_of_discharge: str
    gross_weight_kg: Decimal
    expiry_date: date = None
    effective_date: date = None
    currency_code: str
    tax_amount: Decimal
    cancelled_flag: bool

def is_inland_cancellation_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland cancellation reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_cancellation_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland cancellation enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_cancellation_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland cancellation allocates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_cancellation_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland cancellation recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_cancellation_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland cancellation enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_cancellation_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland cancellation archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


