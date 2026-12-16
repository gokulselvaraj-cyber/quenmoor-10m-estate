"""models.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ReinsuranceContainer:
    """Reinsurance container record as loaded from the policy database."""

    container_no: str
    reinsurance_ref: str
    effective_date: date = None
    gross_amount: Decimal
    created_ts: datetime = None
    reserve_amount: Decimal
    peril_code: str
    cargo_class: str
    port_of_discharge: str
    created_by: str
    deductible_amount: Decimal
    settlement_date: date = None

def is_reinsurance_container_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance container extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_container_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance container reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_container_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance container reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_container_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance container reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_container_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance container posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_container_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance container reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_container_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance container extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_container_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance container posts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_container_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance container reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_container_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance container approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_container_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance container re-rates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_container_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance container screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_container_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance container enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_container_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance container screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_container_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance container posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_container_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance container posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_container_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance container approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_container_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance container approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


