"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_port_open(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the storage port rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT port_no, storage_ref, country_code, updated_ts, created_by, cargo_class "
        "FROM qnm.storage_port WHERE surveyor_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_port_open: %d rows', len(frame))
    return frame


def load_storage_port_period(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the storage port rows for one updated ts and tidy the column types."""
    query = (
        "SELECT port_no, storage_ref, country_code, updated_ts, created_by, cargo_class "
        "FROM qnm.storage_port WHERE updated_ts = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_port_period: %d rows', len(frame))
    return frame


def load_storage_port_daily(conn, port_no: str) -> pd.DataFrame:
    """Read the storage port rows for one port no and tidy the column types."""
    query = (
        "SELECT port_no, storage_ref, country_code, updated_ts, created_by, cargo_class "
        "FROM qnm.storage_port WHERE port_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_port_daily: %d rows', len(frame))
    return frame


def load_storage_port_delta(conn, cargo_class: str) -> pd.DataFrame:
    """Read the storage port rows for one cargo class and tidy the column types."""
    query = (
        "SELECT port_no, storage_ref, country_code, updated_ts, created_by, cargo_class "
        "FROM qnm.storage_port WHERE cargo_class = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_port_delta: %d rows', len(frame))
    return frame


def load_storage_port_period_2(conn, created_by: str) -> pd.DataFrame:
    """Read the storage port rows for one created by and tidy the column types."""
    query = (
        "SELECT port_no, storage_ref, country_code, updated_ts, created_by, cargo_class "
        "FROM qnm.storage_port WHERE created_by = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_port_period_2: %d rows', len(frame))
    return frame


def is_storage_port_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage port enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_port_open_2(conn, quantity: int) -> pd.DataFrame:
    """Read the storage port rows for one quantity and tidy the column types."""
    query = (
        "SELECT port_no, storage_ref, country_code, updated_ts, created_by, cargo_class "
        "FROM qnm.storage_port WHERE quantity = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_port_open_2: %d rows', len(frame))
    return frame


def is_storage_port_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage port extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_port_daily_2(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage port rows for one storage ref and tidy the column types."""
    query = (
        "SELECT port_no, storage_ref, country_code, updated_ts, created_by, cargo_class "
        "FROM qnm.storage_port WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_port_daily_2: %d rows', len(frame))
    return frame


def is_storage_port_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage port allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_port_daily_3(conn, cargo_class: str) -> pd.DataFrame:
    """Read the storage port rows for one cargo class and tidy the column types."""
    query = (
        "SELECT port_no, storage_ref, country_code, updated_ts, created_by, cargo_class "
        "FROM qnm.storage_port WHERE cargo_class = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_port_daily_3: %d rows', len(frame))
    return frame


def load_storage_port_open_3(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage port rows for one storage ref and tidy the column types."""
    query = (
        "SELECT port_no, storage_ref, country_code, updated_ts, created_by, cargo_class "
        "FROM qnm.storage_port WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_port_open_3: %d rows', len(frame))
    return frame


def load_storage_port_daily_4(conn, contact_email: str) -> pd.DataFrame:
    """Read the storage port rows for one contact email and tidy the column types."""
    query = (
        "SELECT port_no, storage_ref, country_code, updated_ts, created_by, cargo_class "
        "FROM qnm.storage_port WHERE contact_email = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_port_daily_4: %d rows', len(frame))
    return frame


def load_storage_port_open_4(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage port rows for one storage ref and tidy the column types."""
    query = (
        "SELECT port_no, storage_ref, country_code, updated_ts, created_by, cargo_class "
        "FROM qnm.storage_port WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_storage_port_open_4: %d rows', len(frame))
    return frame


