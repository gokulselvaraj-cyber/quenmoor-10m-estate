"""models.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class OffshoreExposure:
    """Offshore exposure record as loaded from the policy database."""

    exposure_no: str
    offshore_ref: str
    sum_insured: Decimal
    peril_code: str
    port_of_loading: str
    priority: int
    tax_amount: Decimal
    contact_email: str
    currency_code: str

def is_offshore_exposure_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore exposure recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_exposure_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore exposure flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_exposure_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore exposure loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_exposure_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore exposure reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_exposure_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore exposure recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_exposure_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore exposure reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_exposure_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore exposure extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_exposure_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore exposure flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_exposure_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore exposure reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_exposure_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore exposure re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


