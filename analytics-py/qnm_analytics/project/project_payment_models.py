"""models.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ProjectPayment:
    """Project payment record as loaded from the policy database."""

    payment_no: str
    project_ref: str
    broker_ref: str
    tax_amount: Decimal
    expiry_date: date = None
    net_amount: Decimal
    rate_pct: Decimal
    created_ts: datetime = None
    vessel_name: str
    surveyor_ref: str
    cargo_class: str
    updated_ts: datetime = None

def is_project_payment_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project payment reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_payment_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project payment re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_payment_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project payment re-rates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_payment_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project payment enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


