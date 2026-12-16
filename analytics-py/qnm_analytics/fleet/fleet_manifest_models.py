"""models.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class FleetManifest:
    """Fleet manifest record as loaded from the policy database."""

    manifest_no: str
    fleet_ref: str
    settlement_date: date = None
    remarks: str
    contact_email: str
    voyage_ref: str
    reserve_amount: Decimal
    net_amount: Decimal
    expiry_date: date = None
    gross_amount: Decimal

def is_fleet_manifest_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet manifest reports on for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_manifest_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet manifest posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_manifest_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet manifest archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_manifest_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet manifest flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_manifest_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet manifest reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_manifest_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet manifest posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_manifest_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet manifest enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


