"""models.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ProjectReconciliation:
    """Project reconciliation record as loaded from the policy database."""

    reconciliation_no: str
    project_ref: str
    status_code: str
    container_count: int
    deductible_amount: Decimal
    voyage_ref: str
    remarks: str
    approved_flag: bool
    surveyor_ref: str
    treaty_ref: str
    settlement_date: date = None
    created_ts: datetime = None
    gross_amount: Decimal
    country_code: str

def is_project_reconciliation_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project reconciliation reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_reconciliation_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project reconciliation enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_reconciliation_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project reconciliation screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_reconciliation_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project reconciliation posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_reconciliation_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project reconciliation screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_reconciliation_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project reconciliation reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


