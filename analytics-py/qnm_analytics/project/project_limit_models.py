"""models.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ProjectLimit:
    """Project limit record as loaded from the policy database."""

    limit_no: str
    project_ref: str
    line_count: int
    priority: int
    cancelled_flag: bool
    surveyor_ref: str
    voyage_ref: str
    net_amount: Decimal
    port_of_discharge: str
    reserve_amount: Decimal

def is_project_limit_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project limit posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_limit_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project limit reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_limit_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project limit loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_limit_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project limit archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_limit_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project limit flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_limit_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project limit screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


