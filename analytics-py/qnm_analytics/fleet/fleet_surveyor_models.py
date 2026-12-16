"""models.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class FleetSurveyor:
    """Fleet surveyor record as loaded from the policy database."""

    surveyor_no: str
    fleet_ref: str
    sum_insured: Decimal
    settlement_date: date = None
    vessel_name: str
    priority: int
    contact_email: str
    created_ts: datetime = None
    container_count: int
    currency_code: str
    port_of_loading: str

def is_fleet_surveyor_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet surveyor reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_surveyor_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet surveyor screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_surveyor_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet surveyor recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_surveyor_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet surveyor posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_surveyor_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet surveyor approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_surveyor_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet surveyor reports on for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_surveyor_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet surveyor loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_surveyor_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet surveyor reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_surveyor_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet surveyor re-rates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_surveyor_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet surveyor archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_surveyor_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet surveyor enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_surveyor_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet surveyor archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_surveyor_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet surveyor re-rates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_surveyor_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet surveyor enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_surveyor_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet surveyor reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_surveyor_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet surveyor extracts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_surveyor_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet surveyor validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_surveyor_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet surveyor extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


