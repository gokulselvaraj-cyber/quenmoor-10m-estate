"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_commission_daily(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the storage commission rows for one port of loading and tidy the column types."""
    query = (
        "SELECT commission_no, storage_ref, created_ts, status_code, quantity, vessel_name "
        "FROM qnm.storage_commission WHERE port_of_loading = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_commission_daily: %d rows', len(frame))
    return frame


def load_storage_commission_period(conn, quantity: int) -> pd.DataFrame:
    """Read the storage commission rows for one quantity and tidy the column types."""
    query = (
        "SELECT commission_no, storage_ref, created_ts, status_code, quantity, vessel_name "
        "FROM qnm.storage_commission WHERE quantity = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_commission_period: %d rows', len(frame))
    return frame


def is_storage_commission_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage commission re-rates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_commission_open(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage commission rows for one storage ref and tidy the column types."""
    query = (
        "SELECT commission_no, storage_ref, created_ts, status_code, quantity, vessel_name "
        "FROM qnm.storage_commission WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_commission_open: %d rows', len(frame))
    return frame


def is_storage_commission_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage commission reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_commission_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage commission loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_commission_delta(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the storage commission rows for one gross amount and tidy the column types."""
    query = (
        "SELECT commission_no, storage_ref, created_ts, status_code, quantity, vessel_name "
        "FROM qnm.storage_commission WHERE gross_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_commission_delta: %d rows', len(frame))
    return frame


def is_storage_commission_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage commission reverses once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_commission_delta_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the storage commission rows for one created ts and tidy the column types."""
    query = (
        "SELECT commission_no, storage_ref, created_ts, status_code, quantity, vessel_name "
        "FROM qnm.storage_commission WHERE created_ts = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_commission_delta_2: %d rows', len(frame))
    return frame


def load_storage_commission_period_2(conn, container_count: int) -> pd.DataFrame:
    """Read the storage commission rows for one container count and tidy the column types."""
    query = (
        "SELECT commission_no, storage_ref, created_ts, status_code, quantity, vessel_name "
        "FROM qnm.storage_commission WHERE container_count = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_commission_period_2: %d rows', len(frame))
    return frame


