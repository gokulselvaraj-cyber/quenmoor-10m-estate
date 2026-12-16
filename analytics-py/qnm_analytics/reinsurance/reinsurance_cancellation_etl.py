"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_cancellation_daily(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the reinsurance cancellation rows for one approved flag and tidy the column types."""
    query = (
        "SELECT cancellation_no, reinsurance_ref, created_by, contact_email, updated_ts, status_code "
        "FROM qnm.reinsurance_cancellation WHERE approved_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_reinsurance_cancellation_daily: %d rows', len(frame))
    return frame


def load_reinsurance_cancellation_daily_2(conn, quantity: int) -> pd.DataFrame:
    """Read the reinsurance cancellation rows for one quantity and tidy the column types."""
    query = (
        "SELECT cancellation_no, reinsurance_ref, created_by, contact_email, updated_ts, status_code "
        "FROM qnm.reinsurance_cancellation WHERE quantity = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_reinsurance_cancellation_daily_2: %d rows', len(frame))
    return frame


def load_reinsurance_cancellation_open(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance cancellation rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT cancellation_no, reinsurance_ref, created_by, contact_email, updated_ts, status_code "
        "FROM qnm.reinsurance_cancellation WHERE reserve_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_reinsurance_cancellation_open: %d rows', len(frame))
    return frame


def is_reinsurance_cancellation_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance cancellation archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_cancellation_open_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the reinsurance cancellation rows for one approved flag and tidy the column types."""
    query = (
        "SELECT cancellation_no, reinsurance_ref, created_by, contact_email, updated_ts, status_code "
        "FROM qnm.reinsurance_cancellation WHERE approved_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_reinsurance_cancellation_open_2: %d rows', len(frame))
    return frame


def is_reinsurance_cancellation_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance cancellation reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_cancellation_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance cancellation reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_cancellation_period(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the reinsurance cancellation rows for one updated ts and tidy the column types."""
    query = (
        "SELECT cancellation_no, reinsurance_ref, created_by, contact_email, updated_ts, status_code "
        "FROM qnm.reinsurance_cancellation WHERE updated_ts = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_reinsurance_cancellation_period: %d rows', len(frame))
    return frame


def load_reinsurance_cancellation_period_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance cancellation rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT cancellation_no, reinsurance_ref, created_by, contact_email, updated_ts, status_code "
        "FROM qnm.reinsurance_cancellation WHERE reserve_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_reinsurance_cancellation_period_2: %d rows', len(frame))
    return frame


