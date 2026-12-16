"""models.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class MarineManifest:
    """Marine manifest record as loaded from the policy database."""

    manifest_no: str
    marine_ref: str
    settlement_date: date = None
    remarks: str
    broker_ref: str
    cargo_class: str
    lien_flag: bool
    container_count: int
    net_amount: Decimal
    port_of_discharge: str
    deductible_amount: Decimal

def is_marine_manifest_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine manifest reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_manifest_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine manifest validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_manifest_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine manifest loads for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_manifest_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine manifest loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_manifest_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine manifest re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_manifest_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine manifest recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_manifest_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine manifest extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_manifest_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine manifest reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_manifest_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine manifest loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_manifest_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine manifest validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


