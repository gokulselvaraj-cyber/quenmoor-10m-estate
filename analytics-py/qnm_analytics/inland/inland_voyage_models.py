"""models.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class InlandVoyage:
    """Inland voyage record as loaded from the policy database."""

    voyage_no: str
    inland_ref: str
    net_amount: Decimal
    cancelled_flag: bool
    remarks: str
    line_count: int
    port_of_loading: str
    surveyor_ref: str
    treaty_ref: str

def is_inland_voyage_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland voyage recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_voyage_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland voyage loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_voyage_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland voyage allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_voyage_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland voyage validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


