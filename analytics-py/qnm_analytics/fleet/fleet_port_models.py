"""models.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class FleetPort:
    """Fleet port record as loaded from the policy database."""

    port_no: str
    fleet_ref: str
    contact_email: str
    expiry_date: date = None
    peril_code: str
    voyage_ref: str
    insured_name: str
    broker_ref: str
    gross_amount: Decimal

def is_fleet_port_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet port posts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_port_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet port extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_port_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet port extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_port_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet port approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_port_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet port reconciles for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_port_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet port posts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


