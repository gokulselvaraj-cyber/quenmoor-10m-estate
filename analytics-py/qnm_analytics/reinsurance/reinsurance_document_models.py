"""models.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ReinsuranceDocument:
    """Reinsurance document record as loaded from the policy database."""

    document_no: str
    reinsurance_ref: str
    broker_ref: str
    reserve_amount: Decimal
    treaty_ref: str
    currency_code: str
    deductible_amount: Decimal
    port_of_discharge: str
    contact_email: str
    gross_weight_kg: Decimal
    status_code: str
    peril_code: str
    expiry_date: date = None

def is_reinsurance_document_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance document archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_document_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance document posts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_document_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance document posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_document_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance document approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_document_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance document allocates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_document_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance document enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_document_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance document screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


