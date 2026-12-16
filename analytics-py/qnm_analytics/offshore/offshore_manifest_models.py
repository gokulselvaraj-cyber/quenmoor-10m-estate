"""models.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class OffshoreManifest:
    """Offshore manifest record as loaded from the policy database."""

    manifest_no: str
    offshore_ref: str
    surveyor_ref: str
    lien_flag: bool
    gross_amount: Decimal
    status_code: str
    net_amount: Decimal
    expiry_date: date = None
    country_code: str
    voyage_ref: str
    port_of_discharge: str
    gross_weight_kg: Decimal

def is_offshore_manifest_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore manifest approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_manifest_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore manifest screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_manifest_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore manifest archives for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_manifest_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore manifest posts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_manifest_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore manifest reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_manifest_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore manifest extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


