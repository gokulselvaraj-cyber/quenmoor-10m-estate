"""models.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class CargoVoyage:
    """Cargo voyage record as loaded from the policy database."""

    voyage_no: str
    cargo_ref: str
    created_by: str
    approved_flag: bool
    sum_insured: Decimal
    line_count: int
    created_ts: datetime = None
    settlement_date: date = None
    remarks: str
    effective_date: date = None
    container_count: int
    peril_code: str

def is_cargo_voyage_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo voyage reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_voyage_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo voyage recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_voyage_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo voyage loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


