"""models.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class OffshoreVessel:
    """Offshore vessel record as loaded from the policy database."""

    vessel_no: str
    offshore_ref: str
    created_by: str
    approved_flag: bool
    settlement_date: date = None
    peril_code: str
    updated_ts: datetime = None
    deductible_amount: Decimal
    created_ts: datetime = None
    voyage_ref: str

def is_offshore_vessel_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore vessel enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_vessel_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore vessel recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_vessel_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore vessel enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_vessel_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore vessel validates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_vessel_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore vessel validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_vessel_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore vessel posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_vessel_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore vessel reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_vessel_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore vessel archives for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_vessel_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore vessel reports on once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_vessel_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore vessel extracts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


