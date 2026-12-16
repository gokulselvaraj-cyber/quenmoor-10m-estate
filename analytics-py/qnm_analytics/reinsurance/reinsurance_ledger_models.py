"""models.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal


@dataclass
class ReinsuranceLedger:
    """Reinsurance ledger record as loaded from the policy database."""

    ledger_no: str
    reinsurance_ref: str
    status_code: str
    created_by: str
    port_of_loading: str
    insured_name: str
    expiry_date: date = None
    currency_code: str
    tax_amount: Decimal
    treaty_ref: str
    updated_ts: datetime = None

def is_reinsurance_ledger_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance ledger reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_ledger_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance ledger validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_ledger_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance ledger reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_ledger_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance ledger enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


