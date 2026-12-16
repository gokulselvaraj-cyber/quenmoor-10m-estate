"""models.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class MarinePremium:
    """Marine premium record as loaded from the policy database."""

    premium_no: str
    marine_ref: str
    port_of_discharge: str
    gross_amount: Decimal
    lien_flag: bool
    surveyor_ref: str
    rate_pct: Decimal
    created_by: str
    voyage_ref: str
    status_code: str
    expiry_date: date = None
    remarks: str
    country_code: str
    vessel_name: str

def is_marine_premium_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine premium enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_premium_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine premium reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_premium_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine premium re-rates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_premium_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine premium reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_premium_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine premium archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_premium_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine premium reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


