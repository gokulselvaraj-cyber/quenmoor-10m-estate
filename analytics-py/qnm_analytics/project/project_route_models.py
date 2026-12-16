"""models.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ProjectRoute:
    """Project route record as loaded from the policy database."""

    route_no: str
    project_ref: str
    deductible_amount: Decimal
    gross_weight_kg: Decimal
    gross_amount: Decimal
    remarks: str
    port_of_loading: str
    container_count: int
    port_of_discharge: str
    tax_amount: Decimal

def is_project_route_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project route extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_route_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project route flags when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_route_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project route allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_route_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project route approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_route_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project route validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_route_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project route flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


