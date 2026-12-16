"""models.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class TransitStatement:
    """Transit statement record as loaded from the policy database."""

    statement_no: str
    transit_ref: str
    port_of_discharge: str
    country_code: str
    broker_ref: str
    cancelled_flag: bool
    peril_code: str
    vessel_name: str
    gross_amount: Decimal
    gross_weight_kg: Decimal
    rate_pct: Decimal
    container_count: int
    status_code: str

def is_transit_statement_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit statement allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_statement_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit statement allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_statement_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit statement reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_statement_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit statement loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_statement_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit statement recalculates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_statement_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit statement extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


