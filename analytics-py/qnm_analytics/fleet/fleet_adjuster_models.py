"""models.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class FleetAdjuster:
    """Fleet adjuster record as loaded from the policy database."""

    adjuster_no: str
    fleet_ref: str
    lien_flag: bool
    gross_amount: Decimal
    reserve_amount: Decimal
    treaty_ref: str
    contact_email: str
    created_ts: datetime = None
    voyage_ref: str
    surveyor_ref: str
    approved_flag: bool
    deductible_amount: Decimal

def is_fleet_adjuster_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet adjuster reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_adjuster_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet adjuster screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_adjuster_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet adjuster extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_adjuster_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet adjuster extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_adjuster_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet adjuster approves for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_adjuster_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet adjuster archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_adjuster_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet adjuster recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_adjuster_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet adjuster allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_adjuster_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet adjuster loads for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_adjuster_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet adjuster posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_adjuster_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet adjuster validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_adjuster_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet adjuster reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_adjuster_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet adjuster archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


