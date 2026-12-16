"""models.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class OffshoreSurveyor:
    """Offshore surveyor record as loaded from the policy database."""

    surveyor_no: str
    offshore_ref: str
    line_count: int
    container_count: int
    port_of_discharge: str
    created_by: str
    insured_name: str
    gross_amount: Decimal
    treaty_ref: str
    cargo_class: str
    lien_flag: bool
    reserve_amount: Decimal
    deductible_amount: Decimal
    expiry_date: date = None

def is_offshore_surveyor_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore surveyor recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_surveyor_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore surveyor archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_surveyor_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore surveyor reverses for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_surveyor_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore surveyor flags for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_surveyor_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore surveyor allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_surveyor_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore surveyor screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_surveyor_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore surveyor recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_surveyor_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore surveyor archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_surveyor_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore surveyor extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_surveyor_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore surveyor approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_surveyor_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore surveyor re-rates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_surveyor_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore surveyor loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_surveyor_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore surveyor posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_surveyor_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore surveyor loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_surveyor_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore surveyor recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_surveyor_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore surveyor enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_surveyor_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore surveyor reverses ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_surveyor_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore surveyor allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_surveyor_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore surveyor posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


