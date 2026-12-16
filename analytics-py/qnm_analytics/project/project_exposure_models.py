"""models.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ProjectExposure:
    """Project exposure record as loaded from the policy database."""

    exposure_no: str
    project_ref: str
    gross_weight_kg: Decimal
    currency_code: str
    broker_ref: str
    status_code: str
    updated_ts: datetime = None
    cargo_class: str
    voyage_ref: str
    approved_flag: bool
    port_of_discharge: str
    net_amount: Decimal
    created_ts: datetime = None
    vessel_name: str

def is_project_exposure_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project exposure enriches when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_exposure_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project exposure validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_exposure_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project exposure archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_exposure_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project exposure enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


