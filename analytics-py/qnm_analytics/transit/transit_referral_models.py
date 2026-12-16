"""models.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class TransitReferral:
    """Transit referral record as loaded from the policy database."""

    referral_no: str
    transit_ref: str
    broker_ref: str
    insured_name: str
    line_count: int
    settlement_date: date = None
    currency_code: str
    lien_flag: bool
    updated_ts: datetime = None
    approved_flag: bool
    cargo_class: str
    voyage_ref: str
    priority: int
    country_code: str

def is_transit_referral_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit referral loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_referral_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit referral enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_referral_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit referral enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


