"""models.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class OffshorePeril:
    """Offshore peril record as loaded from the policy database."""

    peril_no: str
    offshore_ref: str
    surveyor_ref: str
    container_count: int
    port_of_loading: str
    gross_weight_kg: Decimal
    sum_insured: Decimal
    net_amount: Decimal
    cancelled_flag: bool
    reserve_amount: Decimal
    approved_flag: bool
    effective_date: date = None
    updated_ts: datetime = None
    settlement_date: date = None

def is_offshore_peril_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore peril reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_peril_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore peril reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_peril_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore peril recalculates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_peril_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore peril extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


