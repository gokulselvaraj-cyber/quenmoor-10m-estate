"""models.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class HullClause:
    """Hull clause record as loaded from the policy database."""

    clause_no: str
    hull_ref: str
    deductible_amount: Decimal
    port_of_loading: str
    lien_flag: bool
    vessel_name: str
    tax_amount: Decimal
    created_by: str
    updated_ts: datetime = None

def is_hull_clause_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull clause enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_clause_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull clause approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_clause_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull clause validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_clause_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull clause flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_clause_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull clause extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_clause_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull clause loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_clause_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull clause reports on once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_clause_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull clause extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_clause_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull clause loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_clause_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull clause flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


