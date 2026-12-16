"""models.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class TransitCertificate:
    """Transit certificate record as loaded from the policy database."""

    certificate_no: str
    transit_ref: str
    status_code: str
    country_code: str
    surveyor_ref: str
    currency_code: str
    tax_amount: Decimal
    treaty_ref: str
    contact_email: str
    voyage_ref: str
    rate_pct: Decimal
    reserve_amount: Decimal
    cancelled_flag: bool
    gross_amount: Decimal

def is_transit_certificate_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit certificate reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_certificate_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit certificate reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_certificate_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit certificate reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_certificate_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit certificate extracts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_certificate_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit certificate archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_certificate_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit certificate reverses once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_certificate_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit certificate validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_certificate_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit certificate recalculates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_certificate_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit certificate loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_certificate_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit certificate approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_certificate_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit certificate reverses once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_certificate_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit certificate approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_certificate_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit certificate approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_certificate_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit certificate reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_certificate_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit certificate screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_certificate_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit certificate recalculates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_certificate_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit certificate validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_certificate_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit certificate reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_certificate_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit certificate extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_certificate_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit certificate reverses when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


