"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_reinsurance_claim_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance claim approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_claim_delta(conn, expiry_date: date) -> pd.DataFrame:
    """Read the reinsurance claim rows for one expiry date and tidy the column types."""
    query = (
        "SELECT claim_no, reinsurance_ref, expiry_date, cargo_class, settlement_date, tax_amount "
        "FROM qnm.reinsurance_claim WHERE expiry_date = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_claim_delta: %d rows', len(frame))
    return frame


def load_reinsurance_claim_period(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance claim rows for one tax amount and tidy the column types."""
    query = (
        "SELECT claim_no, reinsurance_ref, expiry_date, cargo_class, settlement_date, tax_amount "
        "FROM qnm.reinsurance_claim WHERE tax_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_claim_period: %d rows', len(frame))
    return frame


def load_reinsurance_claim_period_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the reinsurance claim rows for one expiry date and tidy the column types."""
    query = (
        "SELECT claim_no, reinsurance_ref, expiry_date, cargo_class, settlement_date, tax_amount "
        "FROM qnm.reinsurance_claim WHERE expiry_date = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_claim_period_2: %d rows', len(frame))
    return frame


def is_reinsurance_claim_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance claim posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_claim_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance claim flags ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_claim_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance claim posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_claim_open(conn, cargo_class: str) -> pd.DataFrame:
    """Read the reinsurance claim rows for one cargo class and tidy the column types."""
    query = (
        "SELECT claim_no, reinsurance_ref, expiry_date, cargo_class, settlement_date, tax_amount "
        "FROM qnm.reinsurance_claim WHERE cargo_class = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_claim_open: %d rows', len(frame))
    return frame


