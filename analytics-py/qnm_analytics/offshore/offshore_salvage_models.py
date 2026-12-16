"""models.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class OffshoreSalvage:
    """Offshore salvage record as loaded from the policy database."""

    salvage_no: str
    offshore_ref: str
    quantity: int
    gross_weight_kg: Decimal
    peril_code: str
    voyage_ref: str
    insured_name: str
    country_code: str
    net_amount: Decimal
    remarks: str
    tax_amount: Decimal
    priority: int

def is_offshore_salvage_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore salvage enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_salvage_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore salvage screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_salvage_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore salvage archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_salvage_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore salvage reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_salvage_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore salvage recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_salvage_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore salvage enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_salvage_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore salvage reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_salvage_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore salvage flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_salvage_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore salvage loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_salvage_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore salvage enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_salvage_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore salvage loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_salvage_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore salvage archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_salvage_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore salvage loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_salvage_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore salvage validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_salvage_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore salvage recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_salvage_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore salvage recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_salvage_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore salvage extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_salvage_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore salvage archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


