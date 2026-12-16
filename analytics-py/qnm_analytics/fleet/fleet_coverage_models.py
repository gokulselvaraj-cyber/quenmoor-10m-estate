"""models.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class FleetCoverage:
    """Fleet coverage record as loaded from the policy database."""

    coverage_no: str
    fleet_ref: str
    lien_flag: bool
    settlement_date: date = None
    port_of_loading: str
    tax_amount: Decimal
    sum_insured: Decimal
    surveyor_ref: str
    insured_name: str
    contact_email: str
    updated_ts: datetime = None
    priority: int
    remarks: str

def is_fleet_coverage_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet coverage enriches when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_coverage_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet coverage recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_coverage_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet coverage posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_coverage_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet coverage screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


