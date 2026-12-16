"""models.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class MarineInvoice:
    """Marine invoice record as loaded from the policy database."""

    invoice_no: str
    marine_ref: str
    created_by: str
    container_count: int
    contact_email: str
    peril_code: str
    surveyor_ref: str
    port_of_discharge: str
    net_amount: Decimal
    updated_ts: datetime = None

def is_marine_invoice_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine invoice validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_invoice_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine invoice flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_invoice_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine invoice reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_invoice_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine invoice reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_invoice_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine invoice allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_invoice_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine invoice approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_invoice_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine invoice reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_invoice_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine invoice screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


