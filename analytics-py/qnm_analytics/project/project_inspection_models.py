"""models.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ProjectInspection:
    """Project inspection record as loaded from the policy database."""

    inspection_no: str
    project_ref: str
    port_of_loading: str
    status_code: str
    cancelled_flag: bool
    expiry_date: date = None
    lien_flag: bool
    approved_flag: bool
    sum_insured: Decimal
    country_code: str
    broker_ref: str
    priority: int
    effective_date: date = None

def is_project_inspection_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project inspection loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_inspection_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project inspection reverses ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_inspection_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project inspection loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_inspection_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project inspection allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_inspection_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project inspection approves for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_inspection_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project inspection extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_inspection_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project inspection validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


