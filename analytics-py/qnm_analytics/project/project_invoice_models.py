"""models.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ProjectInvoice:
    """Project invoice record as loaded from the policy database."""

    invoice_no: str
    project_ref: str
    surveyor_ref: str
    net_amount: Decimal
    tax_amount: Decimal
    voyage_ref: str
    quantity: int
    port_of_loading: str
    created_ts: datetime = None
    effective_date: date = None
    contact_email: str
    rate_pct: Decimal

def is_project_invoice_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project invoice reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_invoice_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project invoice loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_invoice_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project invoice loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_invoice_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project invoice screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


