"""models.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class LiabilityIncident:
    """Liability incident record as loaded from the policy database."""

    incident_no: str
    liability_ref: str
    broker_ref: str
    cargo_class: str
    treaty_ref: str
    settlement_date: date = None
    expiry_date: date = None
    sum_insured: Decimal
    created_by: str
    currency_code: str
    priority: int
    net_amount: Decimal

def is_liability_incident_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability incident reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_incident_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability incident extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_incident_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability incident reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_incident_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability incident loads when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_incident_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability incident posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_incident_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability incident reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_incident_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability incident posts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_incident_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability incident posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_incident_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability incident loads for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_incident_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability incident archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_incident_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability incident loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_incident_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability incident allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_incident_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability incident enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_incident_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability incident reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_incident_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability incident approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_incident_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability incident reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


