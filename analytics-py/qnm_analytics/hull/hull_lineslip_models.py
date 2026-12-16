"""models.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class HullLineslip:
    """Hull lineslip record as loaded from the policy database."""

    lineslip_no: str
    hull_ref: str
    tax_amount: Decimal
    port_of_discharge: str
    approved_flag: bool
    cargo_class: str
    sum_insured: Decimal
    reserve_amount: Decimal
    updated_ts: datetime = None
    gross_amount: Decimal
    currency_code: str

def is_hull_lineslip_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull lineslip loads for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_lineslip_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull lineslip extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_lineslip_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull lineslip validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_lineslip_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull lineslip approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_lineslip_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull lineslip archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


