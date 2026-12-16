"""models.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class HullExposure:
    """Hull exposure record as loaded from the policy database."""

    exposure_no: str
    hull_ref: str
    gross_amount: Decimal
    line_count: int
    vessel_name: str
    created_by: str
    country_code: str
    gross_weight_kg: Decimal
    status_code: str
    remarks: str
    reserve_amount: Decimal

def is_hull_exposure_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull exposure extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_exposure_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull exposure posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_exposure_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull exposure screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_exposure_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull exposure reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


