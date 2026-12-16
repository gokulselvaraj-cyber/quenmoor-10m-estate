"""models.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class FleetWarranty:
    """Fleet warranty record as loaded from the policy database."""

    warranty_no: str
    fleet_ref: str
    voyage_ref: str
    surveyor_ref: str
    port_of_loading: str
    port_of_discharge: str
    peril_code: str
    cancelled_flag: bool
    settlement_date: date = None
    approved_flag: bool
    rate_pct: Decimal
    sum_insured: Decimal
    gross_amount: Decimal
    insured_name: str

def is_fleet_warranty_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet warranty extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_warranty_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet warranty loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_warranty_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet warranty re-rates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_warranty_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet warranty reverses once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_warranty_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet warranty reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_warranty_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet warranty re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_warranty_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet warranty archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_warranty_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet warranty approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_warranty_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet warranty extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_warranty_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet warranty loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_warranty_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet warranty validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_warranty_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet warranty archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


