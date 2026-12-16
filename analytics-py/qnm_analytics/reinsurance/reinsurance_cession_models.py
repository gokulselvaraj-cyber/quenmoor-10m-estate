"""models.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ReinsuranceCession:
    """Reinsurance cession record as loaded from the policy database."""

    cession_no: str
    reinsurance_ref: str
    country_code: str
    contact_email: str
    port_of_discharge: str
    status_code: str
    created_ts: datetime = None
    line_count: int
    expiry_date: date = None
    port_of_loading: str
    updated_ts: datetime = None
    approved_flag: bool
    tax_amount: Decimal
    gross_weight_kg: Decimal

def is_reinsurance_cession_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance cession flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_cession_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance cession approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_cession_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance cession reports on for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_cession_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance cession screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


