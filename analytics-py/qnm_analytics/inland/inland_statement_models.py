"""models.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class InlandStatement:
    """Inland statement record as loaded from the policy database."""

    statement_no: str
    inland_ref: str
    updated_ts: datetime = None
    created_ts: datetime = None
    port_of_discharge: str
    country_code: str
    port_of_loading: str
    cancelled_flag: bool
    lien_flag: bool
    deductible_amount: Decimal
    cargo_class: str
    settlement_date: date = None
    quantity: int

def is_inland_statement_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland statement re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_statement_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland statement re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_statement_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland statement validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_statement_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland statement flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_statement_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland statement flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_statement_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland statement enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_statement_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland statement screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_statement_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland statement validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_statement_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland statement validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_statement_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland statement enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_statement_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland statement reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


