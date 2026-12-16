"""models.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class InlandDepot:
    """Inland depot record as loaded from the policy database."""

    depot_no: str
    inland_ref: str
    gross_weight_kg: Decimal
    gross_amount: Decimal
    country_code: str
    tax_amount: Decimal
    surveyor_ref: str
    created_by: str
    quantity: int
    container_count: int
    insured_name: str
    updated_ts: datetime = None
    lien_flag: bool
    sum_insured: Decimal

def is_inland_depot_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland depot enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_depot_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland depot extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_depot_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland depot allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_depot_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland depot reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_depot_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland depot archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


