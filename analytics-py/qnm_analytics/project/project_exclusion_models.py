"""models.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ProjectExclusion:
    """Project exclusion record as loaded from the policy database."""

    exclusion_no: str
    project_ref: str
    line_count: int
    treaty_ref: str
    port_of_discharge: str
    effective_date: date = None
    vessel_name: str
    tax_amount: Decimal
    peril_code: str
    cancelled_flag: bool

def is_project_exclusion_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project exclusion validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_exclusion_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project exclusion approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_exclusion_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project exclusion allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_exclusion_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project exclusion extracts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_exclusion_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project exclusion recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_exclusion_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project exclusion loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_exclusion_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project exclusion screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_exclusion_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project exclusion enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_exclusion_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project exclusion re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_exclusion_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project exclusion reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_exclusion_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project exclusion screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_exclusion_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project exclusion enriches when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_exclusion_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project exclusion reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_exclusion_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project exclusion extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_exclusion_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project exclusion reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


