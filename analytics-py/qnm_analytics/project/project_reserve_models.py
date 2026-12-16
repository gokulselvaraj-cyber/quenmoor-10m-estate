"""models.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ProjectReserve:
    """Project reserve record as loaded from the policy database."""

    reserve_no: str
    project_ref: str
    container_count: int
    created_ts: datetime = None
    gross_amount: Decimal
    quantity: int
    broker_ref: str
    voyage_ref: str
    cancelled_flag: bool
    effective_date: date = None
    updated_ts: datetime = None
    status_code: str
    net_amount: Decimal
    line_count: int

def is_project_reserve_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project reserve extracts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_reserve_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project reserve flags ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_reserve_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project reserve archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_reserve_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project reserve reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_reserve_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project reserve posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_reserve_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project reserve enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_reserve_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project reserve re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


