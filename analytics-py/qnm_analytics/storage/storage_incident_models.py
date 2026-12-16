"""models.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class StorageIncident:
    """Storage incident record as loaded from the policy database."""

    incident_no: str
    storage_ref: str
    insured_name: str
    tax_amount: Decimal
    approved_flag: bool
    created_by: str
    rate_pct: Decimal
    quantity: int
    peril_code: str
    treaty_ref: str
    status_code: str
    created_ts: datetime = None
    deductible_amount: Decimal

def is_storage_incident_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage incident flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_incident_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage incident reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_incident_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage incident reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_incident_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage incident posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_incident_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage incident reverses for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_incident_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage incident posts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_incident_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage incident posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_incident_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage incident posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_incident_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage incident loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_incident_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage incident reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_incident_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage incident screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_incident_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage incident reverses for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_incident_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage incident posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_incident_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage incident flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_incident_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage incident reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_incident_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage incident enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


