"""models.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class OffshoreCarrier:
    """Offshore carrier record as loaded from the policy database."""

    carrier_no: str
    offshore_ref: str
    net_amount: Decimal
    cargo_class: str
    settlement_date: date = None
    voyage_ref: str
    created_ts: datetime = None
    peril_code: str
    gross_amount: Decimal
    insured_name: str
    vessel_name: str

def is_offshore_carrier_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore carrier enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_carrier_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore carrier flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_carrier_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore carrier reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_carrier_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore carrier enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_carrier_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore carrier validates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_carrier_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore carrier screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_carrier_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore carrier reverses when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_carrier_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore carrier loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_carrier_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore carrier recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_carrier_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore carrier loads when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_carrier_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore carrier extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_carrier_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore carrier screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_carrier_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore carrier reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_carrier_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore carrier enriches when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_carrier_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore carrier allocates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


