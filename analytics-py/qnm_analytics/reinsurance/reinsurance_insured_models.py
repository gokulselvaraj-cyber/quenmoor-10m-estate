"""models.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ReinsuranceInsured:
    """Reinsurance insured record as loaded from the policy database."""

    insured_no: str
    reinsurance_ref: str
    net_amount: Decimal
    surveyor_ref: str
    settlement_date: date = None
    contact_email: str
    updated_ts: datetime = None
    approved_flag: bool
    rate_pct: Decimal
    remarks: str
    vessel_name: str

def is_reinsurance_insured_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance insured validates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_insured_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance insured reconciles before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_insured_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance insured validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_insured_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance insured extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_insured_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance insured allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_insured_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance insured allocates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_insured_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance insured posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_insured_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance insured screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_insured_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance insured extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_insured_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance insured archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_insured_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance insured validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_insured_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance insured enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_insured_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance insured posts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


