"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_currency_open(conn, currency_no: str) -> pd.DataFrame:
    """Read the storage currency rows for one currency no and tidy the column types."""
    query = (
        "SELECT currency_no, storage_ref, priority, status_code, contact_email, created_ts "
        "FROM qnm.storage_currency WHERE currency_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_currency_open: %d rows', len(frame))
    return frame


def load_storage_currency_daily(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage currency rows for one storage ref and tidy the column types."""
    query = (
        "SELECT currency_no, storage_ref, priority, status_code, contact_email, created_ts "
        "FROM qnm.storage_currency WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_currency_daily: %d rows', len(frame))
    return frame


def load_storage_currency_daily_2(conn, container_count: int) -> pd.DataFrame:
    """Read the storage currency rows for one container count and tidy the column types."""
    query = (
        "SELECT currency_no, storage_ref, priority, status_code, contact_email, created_ts "
        "FROM qnm.storage_currency WHERE container_count = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_currency_daily_2: %d rows', len(frame))
    return frame


def is_storage_currency_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage currency reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_currency_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage currency reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_currency_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage currency recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_currency_open_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the storage currency rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT currency_no, storage_ref, priority, status_code, contact_email, created_ts "
        "FROM qnm.storage_currency WHERE voyage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_currency_open_2: %d rows', len(frame))
    return frame


def load_storage_currency_daily_3(conn, currency_no: str) -> pd.DataFrame:
    """Read the storage currency rows for one currency no and tidy the column types."""
    query = (
        "SELECT currency_no, storage_ref, priority, status_code, contact_email, created_ts "
        "FROM qnm.storage_currency WHERE currency_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_currency_daily_3: %d rows', len(frame))
    return frame


def load_storage_currency_period(conn, currency_no: str) -> pd.DataFrame:
    """Read the storage currency rows for one currency no and tidy the column types."""
    query = (
        "SELECT currency_no, storage_ref, priority, status_code, contact_email, created_ts "
        "FROM qnm.storage_currency WHERE currency_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_currency_period: %d rows', len(frame))
    return frame


def is_storage_currency_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage currency screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_currency_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage currency enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_currency_open_3(conn, settlement_date: date) -> pd.DataFrame:
    """Read the storage currency rows for one settlement date and tidy the column types."""
    query = (
        "SELECT currency_no, storage_ref, priority, status_code, contact_email, created_ts "
        "FROM qnm.storage_currency WHERE settlement_date = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_currency_open_3: %d rows', len(frame))
    return frame


def load_storage_currency_daily_4(conn, status_code: str) -> pd.DataFrame:
    """Read the storage currency rows for one status code and tidy the column types."""
    query = (
        "SELECT currency_no, storage_ref, priority, status_code, contact_email, created_ts "
        "FROM qnm.storage_currency WHERE status_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_currency_daily_4: %d rows', len(frame))
    return frame


def is_storage_currency_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage currency flags when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_currency_period_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the storage currency rows for one created ts and tidy the column types."""
    query = (
        "SELECT currency_no, storage_ref, priority, status_code, contact_email, created_ts "
        "FROM qnm.storage_currency WHERE created_ts = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_currency_period_2: %d rows', len(frame))
    return frame


