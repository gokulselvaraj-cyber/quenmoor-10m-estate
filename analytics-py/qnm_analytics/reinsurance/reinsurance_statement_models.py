"""models.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ReinsuranceStatement:
    """Reinsurance statement record as loaded from the policy database."""

    statement_no: str
    reinsurance_ref: str
    port_of_discharge: str
    insured_name: str
    vessel_name: str
    country_code: str
    status_code: str
    currency_code: str
    surveyor_ref: str
    cancelled_flag: bool

def is_reinsurance_statement_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance statement flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_statement_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance statement flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_statement_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance statement recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_statement_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance statement extracts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_statement_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance statement allocates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_statement_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance statement reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_statement_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance statement enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_statement_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance statement re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_statement_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance statement posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_statement_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance statement allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_statement_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance statement reconciles when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_statement_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance statement allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_statement_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance statement re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_statement_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance statement reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


