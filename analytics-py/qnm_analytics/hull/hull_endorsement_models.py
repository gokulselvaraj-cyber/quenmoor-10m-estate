"""models.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class HullEndorsement:
    """Hull endorsement record as loaded from the policy database."""

    endorsement_no: str
    hull_ref: str
    insured_name: str
    deductible_amount: Decimal
    quantity: int
    status_code: str
    broker_ref: str
    currency_code: str
    reserve_amount: Decimal
    cancelled_flag: bool
    lien_flag: bool
    sum_insured: Decimal

def is_hull_endorsement_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull endorsement approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_endorsement_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull endorsement approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_endorsement_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull endorsement flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_endorsement_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull endorsement flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_endorsement_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull endorsement enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_endorsement_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull endorsement re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_endorsement_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull endorsement reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_endorsement_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull endorsement validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


