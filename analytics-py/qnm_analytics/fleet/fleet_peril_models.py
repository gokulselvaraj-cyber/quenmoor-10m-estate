"""models.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class FleetPeril:
    """Fleet peril record as loaded from the policy database."""

    peril_no: str
    fleet_ref: str
    insured_name: str
    peril_code: str
    tax_amount: Decimal
    approved_flag: bool
    sum_insured: Decimal
    settlement_date: date = None
    remarks: str

def is_fleet_peril_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet peril reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_peril_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet peril archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_peril_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet peril validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_peril_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet peril reconciles for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_peril_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet peril loads when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_peril_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet peril reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_peril_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet peril validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_peril_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet peril posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_peril_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet peril reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_peril_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet peril re-rates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


