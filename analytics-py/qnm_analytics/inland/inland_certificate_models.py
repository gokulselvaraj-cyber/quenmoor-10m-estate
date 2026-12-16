"""models.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class InlandCertificate:
    """Inland certificate record as loaded from the policy database."""

    certificate_no: str
    inland_ref: str
    status_code: str
    contact_email: str
    port_of_discharge: str
    created_ts: datetime = None
    port_of_loading: str
    gross_weight_kg: Decimal
    expiry_date: date = None
    lien_flag: bool
    voyage_ref: str
    cancelled_flag: bool
    currency_code: str
    remarks: str

def is_inland_certificate_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland certificate approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_certificate_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland certificate loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_certificate_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland certificate reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_certificate_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland certificate recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_certificate_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland certificate archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_certificate_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland certificate flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_certificate_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland certificate posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_certificate_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland certificate screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_certificate_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland certificate screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_certificate_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland certificate enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_certificate_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland certificate extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_certificate_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland certificate posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


