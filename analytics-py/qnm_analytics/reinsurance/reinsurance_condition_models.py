"""models.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ReinsuranceCondition:
    """Reinsurance condition record as loaded from the policy database."""

    condition_no: str
    reinsurance_ref: str
    port_of_loading: str
    created_by: str
    cancelled_flag: bool
    container_count: int
    lien_flag: bool
    effective_date: date = None
    insured_name: str
    quantity: int
    broker_ref: str
    vessel_name: str
    port_of_discharge: str
    updated_ts: datetime = None

def is_reinsurance_condition_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance condition validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_condition_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance condition recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_condition_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance condition extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_condition_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance condition screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_condition_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance condition screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_condition_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance condition reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_condition_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance condition re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_condition_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance condition reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_condition_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance condition reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_condition_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance condition loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_condition_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance condition reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_condition_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance condition screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_condition_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance condition extracts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_condition_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance condition enriches when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_condition_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance condition reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


