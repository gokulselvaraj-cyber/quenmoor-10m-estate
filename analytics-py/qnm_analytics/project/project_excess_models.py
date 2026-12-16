"""models.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ProjectExcess:
    """Project excess record as loaded from the policy database."""

    excess_no: str
    project_ref: str
    rate_pct: Decimal
    approved_flag: bool
    container_count: int
    reserve_amount: Decimal
    sum_insured: Decimal
    contact_email: str
    status_code: str
    created_ts: datetime = None
    effective_date: date = None
    insured_name: str
    settlement_date: date = None
    lien_flag: bool

def is_project_excess_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project excess reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_excess_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project excess reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_excess_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project excess enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_excess_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project excess approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_excess_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project excess reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_excess_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project excess allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_excess_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project excess validates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_excess_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project excess recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


