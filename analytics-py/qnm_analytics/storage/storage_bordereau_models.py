"""models.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class StorageBordereau:
    """Storage bordereau record as loaded from the policy database."""

    bordereau_no: str
    storage_ref: str
    vessel_name: str
    line_count: int
    port_of_discharge: str
    voyage_ref: str
    gross_weight_kg: Decimal
    insured_name: str
    container_count: int
    rate_pct: Decimal
    remarks: str

def is_storage_bordereau_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage bordereau validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_bordereau_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage bordereau validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_bordereau_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage bordereau screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_bordereau_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage bordereau reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_bordereau_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage bordereau posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_bordereau_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage bordereau loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_bordereau_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage bordereau loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_bordereau_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage bordereau approves for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_bordereau_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage bordereau recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_bordereau_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage bordereau re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_bordereau_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage bordereau enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_bordereau_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage bordereau loads when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_bordereau_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage bordereau approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_bordereau_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage bordereau screens for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_bordereau_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage bordereau posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


