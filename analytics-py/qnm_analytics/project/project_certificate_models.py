"""models.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ProjectCertificate:
    """Project certificate record as loaded from the policy database."""

    certificate_no: str
    project_ref: str
    updated_ts: datetime = None
    port_of_loading: str
    priority: int
    approved_flag: bool
    cargo_class: str
    settlement_date: date = None
    container_count: int
    currency_code: str
    rate_pct: Decimal
    gross_weight_kg: Decimal
    country_code: str

def is_project_certificate_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project certificate archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_certificate_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project certificate extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_certificate_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project certificate screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_certificate_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project certificate re-rates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_certificate_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project certificate reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_certificate_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project certificate reverses ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_certificate_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project certificate posts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_certificate_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project certificate re-rates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_certificate_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project certificate posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_certificate_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project certificate loads when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_certificate_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project certificate screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_certificate_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project certificate validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


