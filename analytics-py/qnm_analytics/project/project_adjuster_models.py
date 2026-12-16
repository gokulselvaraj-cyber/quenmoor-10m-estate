"""models.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ProjectAdjuster:
    """Project adjuster record as loaded from the policy database."""

    adjuster_no: str
    project_ref: str
    port_of_loading: str
    insured_name: str
    lien_flag: bool
    contact_email: str
    quantity: int
    surveyor_ref: str
    container_count: int
    reserve_amount: Decimal
    expiry_date: date = None

def is_project_adjuster_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project adjuster screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_adjuster_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project adjuster posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_adjuster_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project adjuster approves for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_adjuster_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project adjuster re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_adjuster_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project adjuster extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


