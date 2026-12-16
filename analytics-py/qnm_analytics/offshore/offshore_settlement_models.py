"""models.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class OffshoreSettlement:
    """Offshore settlement record as loaded from the policy database."""

    settlement_no: str
    offshore_ref: str
    port_of_discharge: str
    reserve_amount: Decimal
    tax_amount: Decimal
    priority: int
    created_by: str
    voyage_ref: str
    updated_ts: datetime = None
    container_count: int
    settlement_date: date = None
    country_code: str
    broker_ref: str

def is_offshore_settlement_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore settlement archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_settlement_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore settlement loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_settlement_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore settlement validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_settlement_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore settlement posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_settlement_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore settlement loads for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_settlement_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore settlement posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_settlement_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore settlement loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


