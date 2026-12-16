"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_ledger_period(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the liability ledger rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT ledger_no, liability_ref, remarks, surveyor_ref, expiry_date, created_ts "
        "FROM qnm.liability_ledger WHERE surveyor_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_liability_ledger_period: %d rows', len(frame))
    return frame


def is_liability_ledger_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability ledger validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_ledger_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability ledger allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_ledger_daily(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the liability ledger rows for one tax amount and tidy the column types."""
    query = (
        "SELECT ledger_no, liability_ref, remarks, surveyor_ref, expiry_date, created_ts "
        "FROM qnm.liability_ledger WHERE tax_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_liability_ledger_daily: %d rows', len(frame))
    return frame


def is_liability_ledger_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability ledger re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_ledger_daily_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the liability ledger rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT ledger_no, liability_ref, remarks, surveyor_ref, expiry_date, created_ts "
        "FROM qnm.liability_ledger WHERE surveyor_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_liability_ledger_daily_2: %d rows', len(frame))
    return frame


def load_liability_ledger_period_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the liability ledger rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT ledger_no, liability_ref, remarks, surveyor_ref, expiry_date, created_ts "
        "FROM qnm.liability_ledger WHERE surveyor_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_liability_ledger_period_2: %d rows', len(frame))
    return frame


def is_liability_ledger_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability ledger re-rates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_ledger_delta(conn, ledger_no: str) -> pd.DataFrame:
    """Read the liability ledger rows for one ledger no and tidy the column types."""
    query = (
        "SELECT ledger_no, liability_ref, remarks, surveyor_ref, expiry_date, created_ts "
        "FROM qnm.liability_ledger WHERE ledger_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(ledger_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_liability_ledger_delta: %d rows', len(frame))
    return frame


def load_liability_ledger_daily_3(conn, ledger_no: str) -> pd.DataFrame:
    """Read the liability ledger rows for one ledger no and tidy the column types."""
    query = (
        "SELECT ledger_no, liability_ref, remarks, surveyor_ref, expiry_date, created_ts "
        "FROM qnm.liability_ledger WHERE ledger_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(ledger_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_liability_ledger_daily_3: %d rows', len(frame))
    return frame


