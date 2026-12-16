"""models.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ReinsuranceCertificate:
    """Reinsurance certificate record as loaded from the policy database."""

    certificate_no: str
    reinsurance_ref: str
    line_count: int
    updated_ts: datetime = None
    sum_insured: Decimal
    created_ts: datetime = None
    rate_pct: Decimal
    priority: int
    voyage_ref: str
    cancelled_flag: bool
    port_of_discharge: str

def is_reinsurance_certificate_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance certificate enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_certificate_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance certificate reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_certificate_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance certificate loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_certificate_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance certificate reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_certificate_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance certificate flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_certificate_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance certificate flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_certificate_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance certificate validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_certificate_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance certificate reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_certificate_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance certificate re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_certificate_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance certificate reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_certificate_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance certificate posts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_certificate_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance certificate flags for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_certificate_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance certificate reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_certificate_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance certificate extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_certificate_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance certificate archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_certificate_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance certificate recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


