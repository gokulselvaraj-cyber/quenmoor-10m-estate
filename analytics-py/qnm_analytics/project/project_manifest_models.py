"""models.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ProjectManifest:
    """Project manifest record as loaded from the policy database."""

    manifest_no: str
    project_ref: str
    insured_name: str
    surveyor_ref: str
    tax_amount: Decimal
    voyage_ref: str
    gross_weight_kg: Decimal
    currency_code: str
    net_amount: Decimal
    line_count: int
    quantity: int
    country_code: str
    sum_insured: Decimal
    port_of_loading: str

def is_project_manifest_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project manifest reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_manifest_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project manifest screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_manifest_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project manifest screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_manifest_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project manifest reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_manifest_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project manifest recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_manifest_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project manifest recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_manifest_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project manifest allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_manifest_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project manifest archives for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_manifest_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project manifest allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_manifest_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project manifest reverses ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_manifest_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project manifest reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_manifest_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project manifest validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


