"""models.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class FleetExcess:
    """Fleet excess record as loaded from the policy database."""

    excess_no: str
    fleet_ref: str
    broker_ref: str
    approved_flag: bool
    rate_pct: Decimal
    sum_insured: Decimal
    cancelled_flag: bool
    lien_flag: bool
    contact_email: str
    priority: int

def is_fleet_excess_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet excess reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_excess_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet excess extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_excess_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet excess posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_excess_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet excess reverses for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_excess_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet excess archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_excess_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet excess screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


