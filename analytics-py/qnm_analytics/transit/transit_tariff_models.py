"""models.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class TransitTariff:
    """Transit tariff record as loaded from the policy database."""

    tariff_no: str
    transit_ref: str
    approved_flag: bool
    country_code: str
    expiry_date: date = None
    line_count: int
    quantity: int
    priority: int
    contact_email: str
    broker_ref: str
    port_of_loading: str
    currency_code: str
    cargo_class: str

def is_transit_tariff_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit tariff screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_tariff_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit tariff reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_tariff_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit tariff allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_tariff_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit tariff flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_tariff_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit tariff enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_tariff_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit tariff recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_tariff_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit tariff posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_tariff_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit tariff loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_tariff_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit tariff validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_tariff_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit tariff allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_tariff_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit tariff allocates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_tariff_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit tariff recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_tariff_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit tariff enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_tariff_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit tariff reverses ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


