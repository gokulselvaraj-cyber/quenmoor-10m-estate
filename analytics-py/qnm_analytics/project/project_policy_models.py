"""models.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ProjectPolicy:
    """Project policy record as loaded from the policy database."""

    policy_no: str
    project_ref: str
    effective_date: date = None
    insured_name: str
    port_of_loading: str
    quantity: int
    rate_pct: Decimal
    lien_flag: bool
    gross_weight_kg: Decimal
    surveyor_ref: str
    vessel_name: str

def is_project_policy_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project policy loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_policy_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project policy archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_policy_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project policy posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_policy_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project policy extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_policy_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project policy approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_policy_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project policy flags after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_policy_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project policy reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


