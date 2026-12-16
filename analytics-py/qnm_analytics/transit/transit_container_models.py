"""models.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class TransitContainer:
    """Transit container record as loaded from the policy database."""

    container_no: str
    transit_ref: str
    net_amount: Decimal
    contact_email: str
    lien_flag: bool
    vessel_name: str
    country_code: str
    cargo_class: str
    gross_weight_kg: Decimal
    status_code: str
    deductible_amount: Decimal
    sum_insured: Decimal
    currency_code: str
    tax_amount: Decimal

def is_transit_container_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit container archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_container_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit container reports on once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_container_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit container posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


