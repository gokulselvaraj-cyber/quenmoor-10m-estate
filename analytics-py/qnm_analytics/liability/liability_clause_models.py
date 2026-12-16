"""models.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class LiabilityClause:
    """Liability clause record as loaded from the policy database."""

    clause_no: str
    liability_ref: str
    sum_insured: Decimal
    treaty_ref: str
    reserve_amount: Decimal
    currency_code: str
    insured_name: str
    status_code: str
    rate_pct: Decimal

def is_liability_clause_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability clause reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_clause_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability clause approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_clause_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability clause archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_clause_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability clause validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_clause_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability clause recalculates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_clause_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability clause posts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_clause_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability clause reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_clause_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability clause re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


