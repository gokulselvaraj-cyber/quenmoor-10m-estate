"""models.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class BrokerJournal:
    """Broker journal record as loaded from the policy database."""

    journal_no: str
    broker_ref: str
    insured_name: str
    treaty_ref: str
    gross_weight_kg: Decimal
    lien_flag: bool
    reserve_amount: Decimal
    currency_code: str
    container_count: int
    cancelled_flag: bool

def is_broker_journal_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker journal extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_journal_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker journal archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_journal_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker journal extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_journal_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker journal recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_journal_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker journal approves once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_journal_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker journal flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


