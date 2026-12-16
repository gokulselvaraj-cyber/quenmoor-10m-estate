"""models.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class LiabilityInstalment:
    """Liability instalment record as loaded from the policy database."""

    instalment_no: str
    liability_ref: str
    cargo_class: str
    broker_ref: str
    remarks: str
    port_of_loading: str
    voyage_ref: str
    effective_date: date = None
    created_by: str
    surveyor_ref: str
    deductible_amount: Decimal
    container_count: int
    port_of_discharge: str

def is_liability_instalment_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability instalment flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_instalment_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability instalment flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_instalment_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability instalment re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_instalment_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability instalment screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


