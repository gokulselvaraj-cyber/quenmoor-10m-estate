"""models.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class CargoTariff:
    """Cargo tariff record as loaded from the policy database."""

    tariff_no: str
    cargo_ref: str
    effective_date: date = None
    reserve_amount: Decimal
    cargo_class: str
    line_count: int
    settlement_date: date = None
    tax_amount: Decimal
    gross_weight_kg: Decimal
    expiry_date: date = None
    voyage_ref: str
    currency_code: str

def is_cargo_tariff_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo tariff archives for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_tariff_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo tariff approves for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_tariff_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo tariff archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_tariff_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo tariff allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_tariff_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo tariff archives for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_tariff_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo tariff reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_tariff_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo tariff approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


