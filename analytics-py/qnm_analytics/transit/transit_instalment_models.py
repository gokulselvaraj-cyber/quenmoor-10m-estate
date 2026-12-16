"""models.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class TransitInstalment:
    """Transit instalment record as loaded from the policy database."""

    instalment_no: str
    transit_ref: str
    quantity: int
    tax_amount: Decimal
    remarks: str
    container_count: int
    line_count: int
    contact_email: str
    reserve_amount: Decimal
    cancelled_flag: bool
    voyage_ref: str
    peril_code: str
    priority: int
    settlement_date: date = None

def is_transit_instalment_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit instalment re-rates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_instalment_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit instalment archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_instalment_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit instalment re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


