"""models.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class FleetRetrocession:
    """Fleet retrocession record as loaded from the policy database."""

    retrocession_no: str
    fleet_ref: str
    country_code: str
    effective_date: date = None
    deductible_amount: Decimal
    insured_name: str
    surveyor_ref: str
    quantity: int
    remarks: str
    updated_ts: datetime = None
    port_of_loading: str

def is_fleet_retrocession_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet retrocession validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_retrocession_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet retrocession posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_retrocession_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet retrocession validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_retrocession_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet retrocession reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_retrocession_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet retrocession validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_retrocession_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet retrocession reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_retrocession_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet retrocession validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


