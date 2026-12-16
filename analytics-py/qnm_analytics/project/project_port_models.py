"""models.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ProjectPort:
    """Project port record as loaded from the policy database."""

    port_no: str
    project_ref: str
    priority: int
    broker_ref: str
    effective_date: date = None
    quantity: int
    remarks: str
    country_code: str
    port_of_loading: str
    settlement_date: date = None
    insured_name: str
    treaty_ref: str
    gross_amount: Decimal

def is_project_port_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project port posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_port_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project port extracts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_port_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project port flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


