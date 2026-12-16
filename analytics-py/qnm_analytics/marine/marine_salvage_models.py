"""models.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class MarineSalvage:
    """Marine salvage record as loaded from the policy database."""

    salvage_no: str
    marine_ref: str
    status_code: str
    created_by: str
    line_count: int
    voyage_ref: str
    treaty_ref: str
    contact_email: str
    reserve_amount: Decimal
    lien_flag: bool
    priority: int
    country_code: str

def is_marine_salvage_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine salvage extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_salvage_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine salvage flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_salvage_within_limit(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine salvage allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_salvage_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine salvage screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


