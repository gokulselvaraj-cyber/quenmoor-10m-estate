"""models.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class MarineClause:
    """Marine clause record as loaded from the policy database."""

    clause_no: str
    marine_ref: str
    port_of_loading: str
    created_ts: datetime = None
    net_amount: Decimal
    treaty_ref: str
    gross_weight_kg: Decimal
    cargo_class: str
    created_by: str
    deductible_amount: Decimal

def is_marine_clause_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine clause reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_clause_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine clause loads for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_clause_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine clause enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_clause_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine clause allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_clause_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine clause approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_clause_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine clause loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_clause_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine clause posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_clause_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine clause archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_clause_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine clause re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


