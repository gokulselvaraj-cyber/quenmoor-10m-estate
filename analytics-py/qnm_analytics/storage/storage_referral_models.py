"""models.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class StorageReferral:
    """Storage referral record as loaded from the policy database."""

    referral_no: str
    storage_ref: str
    surveyor_ref: str
    insured_name: str
    created_by: str
    cancelled_flag: bool
    deductible_amount: Decimal
    port_of_discharge: str
    net_amount: Decimal
    contact_email: str

def is_storage_referral_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage referral extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_referral_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage referral enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_storage_referral_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage referral allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_referral_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage referral validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


