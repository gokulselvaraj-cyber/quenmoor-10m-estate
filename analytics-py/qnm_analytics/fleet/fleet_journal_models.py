"""models.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class FleetJournal:
    """Fleet journal record as loaded from the policy database."""

    journal_no: str
    fleet_ref: str
    created_by: str
    approved_flag: bool
    effective_date: date = None
    vessel_name: str
    port_of_discharge: str
    treaty_ref: str
    settlement_date: date = None
    updated_ts: datetime = None
    insured_name: str

def is_fleet_journal_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet journal archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_journal_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet journal posts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_journal_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet journal extracts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_journal_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet journal posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_journal_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet journal allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_journal_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet journal reconciles before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_journal_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet journal enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_journal_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet journal posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_journal_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet journal archives so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_fleet_journal_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet journal archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_journal_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet journal re-rates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_journal_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet journal flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


