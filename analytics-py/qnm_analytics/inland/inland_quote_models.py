"""models.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class InlandQuote:
    """Inland quote record as loaded from the policy database."""

    quote_no: str
    inland_ref: str
    deductible_amount: Decimal
    rate_pct: Decimal
    treaty_ref: str
    surveyor_ref: str
    sum_insured: Decimal
    lien_flag: bool
    line_count: int
    peril_code: str
    created_ts: datetime = None
    effective_date: date = None
    updated_ts: datetime = None

def is_inland_quote_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland quote validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_quote_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland quote extracts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_quote_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland quote enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_quote_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland quote reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_quote_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland quote reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


