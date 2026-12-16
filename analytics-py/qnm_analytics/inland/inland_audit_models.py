"""models.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class InlandAudit:
    """Inland audit record as loaded from the policy database."""

    audit_no: str
    inland_ref: str
    tax_amount: Decimal
    country_code: str
    line_count: int
    quantity: int
    effective_date: date = None
    reserve_amount: Decimal
    insured_name: str
    created_ts: datetime = None
    deductible_amount: Decimal
    port_of_discharge: str
    gross_amount: Decimal

def is_inland_audit_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland audit recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_audit_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland audit enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_audit_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland audit enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_audit_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland audit archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_audit_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland audit re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


