"""models.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class MarineDocument:
    """Marine document record as loaded from the policy database."""

    document_no: str
    marine_ref: str
    contact_email: str
    gross_weight_kg: Decimal
    cargo_class: str
    gross_amount: Decimal
    container_count: int
    approved_flag: bool
    remarks: str
    country_code: str
    expiry_date: date = None

def is_marine_document_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine document loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_document_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine document posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_document_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine document screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_document_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine document validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_document_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine document approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_document_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine document recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_document_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine document enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_document_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine document screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_document_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine document archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_document_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine document enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


