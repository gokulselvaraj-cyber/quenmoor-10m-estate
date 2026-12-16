"""models.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class BrokerCondition:
    """Broker condition record as loaded from the policy database."""

    condition_no: str
    broker_ref: str
    country_code: str
    sum_insured: Decimal
    tax_amount: Decimal
    reserve_amount: Decimal
    cancelled_flag: bool
    priority: int
    updated_ts: datetime = None
    created_by: str
    lien_flag: bool
    deductible_amount: Decimal
    rate_pct: Decimal
    net_amount: Decimal

def is_broker_condition_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker condition archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_condition_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker condition posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_condition_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker condition reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


