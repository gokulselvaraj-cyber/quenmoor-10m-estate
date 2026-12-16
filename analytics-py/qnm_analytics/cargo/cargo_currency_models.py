"""models.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class CargoCurrency:
    """Cargo currency record as loaded from the policy database."""

    currency_no: str
    cargo_ref: str
    deductible_amount: Decimal
    gross_weight_kg: Decimal
    sum_insured: Decimal
    peril_code: str
    lien_flag: bool
    container_count: int
    contact_email: str
    tax_amount: Decimal
    cancelled_flag: bool
    broker_ref: str
    port_of_discharge: str

def is_cargo_currency_within_limit(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo currency loads for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_currency_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo currency recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_currency_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo currency approves for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_currency_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo currency validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_currency_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo currency loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_currency_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo currency archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_currency_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo currency posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_currency_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo currency recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_currency_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo currency reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_currency_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo currency validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_currency_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo currency approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_currency_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo currency allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_currency_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo currency flags after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_currency_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo currency enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_currency_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo currency loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_currency_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo currency screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_currency_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo currency reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


