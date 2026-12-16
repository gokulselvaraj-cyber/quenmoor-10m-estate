"""models.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class MarineIncident:
    """Marine incident record as loaded from the policy database."""

    incident_no: str
    marine_ref: str
    insured_name: str
    effective_date: date = None
    voyage_ref: str
    line_count: int
    status_code: str
    tax_amount: Decimal
    deductible_amount: Decimal

def is_marine_incident_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine incident recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_incident_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine incident approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_incident_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine incident enriches when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_incident_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine incident screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_incident_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine incident archives so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_incident_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine incident loads for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_incident_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine incident loads for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_incident_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine incident posts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_incident_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine incident reverses once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_incident_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine incident allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_incident_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine incident posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_incident_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine incident reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_incident_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine incident flags when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_incident_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine incident loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_incident_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine incident enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_incident_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine incident reports on for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_incident_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine incident re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_incident_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine incident reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_incident_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine incident archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_incident_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine incident recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_incident_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine incident screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


