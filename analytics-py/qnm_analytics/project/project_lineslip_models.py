"""models.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ProjectLineslip:
    """Project lineslip record as loaded from the policy database."""

    lineslip_no: str
    project_ref: str
    cancelled_flag: bool
    quantity: int
    voyage_ref: str
    treaty_ref: str
    vessel_name: str
    port_of_discharge: str
    gross_weight_kg: Decimal
    broker_ref: str
    cargo_class: str
    created_ts: datetime = None

def is_project_lineslip_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project lineslip enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_lineslip_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project lineslip reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_lineslip_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project lineslip recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_lineslip_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project lineslip screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_lineslip_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project lineslip validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_lineslip_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project lineslip flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_lineslip_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project lineslip recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_lineslip_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project lineslip reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_lineslip_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project lineslip screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_lineslip_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project lineslip posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_lineslip_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project lineslip allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_lineslip_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project lineslip archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_lineslip_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project lineslip re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_lineslip_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project lineslip reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_lineslip_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project lineslip screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


