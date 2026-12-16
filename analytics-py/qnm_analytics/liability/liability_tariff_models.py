"""models.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class LiabilityTariff:
    """Liability tariff record as loaded from the policy database."""

    tariff_no: str
    liability_ref: str
    lien_flag: bool
    port_of_discharge: str
    container_count: int
    broker_ref: str
    vessel_name: str
    currency_code: str
    updated_ts: datetime = None
    port_of_loading: str

def is_liability_tariff_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability tariff loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_tariff_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability tariff approves for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_tariff_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability tariff loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_tariff_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability tariff enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_tariff_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability tariff validates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_tariff_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability tariff extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_tariff_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability tariff reports on for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_tariff_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability tariff archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_tariff_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability tariff re-rates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_tariff_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability tariff flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_tariff_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability tariff reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_tariff_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability tariff loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_tariff_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability tariff re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_tariff_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability tariff loads for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_tariff_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability tariff allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_tariff_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability tariff reconciles when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_tariff_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability tariff reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


