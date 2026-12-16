"""models.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ProjectDeductible:
    """Project deductible record as loaded from the policy database."""

    deductible_no: str
    project_ref: str
    broker_ref: str
    gross_amount: Decimal
    vessel_name: str
    rate_pct: Decimal
    quantity: int
    created_by: str
    created_ts: datetime = None
    country_code: str
    peril_code: str
    port_of_loading: str
    line_count: int
    priority: int

def is_project_deductible_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project deductible reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_deductible_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project deductible extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_deductible_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project deductible extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_deductible_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project deductible reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_deductible_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project deductible flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_deductible_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project deductible approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_deductible_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project deductible allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_deductible_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project deductible recalculates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_deductible_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project deductible screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_deductible_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project deductible posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_deductible_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project deductible reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_deductible_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project deductible enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_deductible_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project deductible allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_deductible_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project deductible screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_deductible_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project deductible allocates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_deductible_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project deductible allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


