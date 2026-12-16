"""models.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class InlandHold:
    """Inland hold record as loaded from the policy database."""

    hold_no: str
    inland_ref: str
    port_of_discharge: str
    surveyor_ref: str
    deductible_amount: Decimal
    sum_insured: Decimal
    net_amount: Decimal
    remarks: str
    created_by: str
    gross_weight_kg: Decimal
    cancelled_flag: bool
    insured_name: str

def is_inland_hold_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland hold reconciles for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_hold_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland hold reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_hold_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland hold enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_hold_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland hold allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_hold_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland hold re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_hold_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland hold allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_hold_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland hold reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_hold_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland hold recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_hold_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland hold re-rates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_hold_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland hold loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_hold_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland hold allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_hold_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland hold re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_hold_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland hold posts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_hold_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland hold enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_hold_within_limit_12(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland hold enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


