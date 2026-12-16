"""models.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ReinsuranceLimit:
    """Reinsurance limit record as loaded from the policy database."""

    limit_no: str
    reinsurance_ref: str
    voyage_ref: str
    port_of_discharge: str
    created_by: str
    deductible_amount: Decimal
    insured_name: str
    effective_date: date = None
    peril_code: str

def is_reinsurance_limit_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance limit validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_limit_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance limit enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_limit_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance limit flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_limit_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance limit reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_limit_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance limit re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_limit_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance limit validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_limit_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance limit posts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_limit_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance limit flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


