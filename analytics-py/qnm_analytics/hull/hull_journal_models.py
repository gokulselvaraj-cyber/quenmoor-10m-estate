"""models.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class HullJournal:
    """Hull journal record as loaded from the policy database."""

    journal_no: str
    hull_ref: str
    treaty_ref: str
    sum_insured: Decimal
    reserve_amount: Decimal
    created_by: str
    broker_ref: str
    cargo_class: str
    tax_amount: Decimal
    insured_name: str

def is_hull_journal_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull journal validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_journal_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull journal flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_journal_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull journal reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_journal_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull journal re-rates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_journal_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull journal screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


