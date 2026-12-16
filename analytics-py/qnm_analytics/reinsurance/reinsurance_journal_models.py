"""models.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ReinsuranceJournal:
    """Reinsurance journal record as loaded from the policy database."""

    journal_no: str
    reinsurance_ref: str
    updated_ts: datetime = None
    deductible_amount: Decimal
    gross_amount: Decimal
    treaty_ref: str
    container_count: int
    effective_date: date = None
    insured_name: str
    net_amount: Decimal

def is_reinsurance_journal_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance journal posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_journal_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance journal reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_journal_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance journal allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_journal_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance journal loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_journal_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance journal posts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_journal_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance journal flags for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_journal_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance journal approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_journal_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance journal posts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_journal_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance journal allocates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_journal_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance journal loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


