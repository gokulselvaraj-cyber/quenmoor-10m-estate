"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_voyage_daily(conn, container_count: int) -> pd.DataFrame:
    """Read the reinsurance voyage rows for one container count and tidy the column types."""
    query = (
        "SELECT voyage_no, reinsurance_ref, created_ts, port_of_loading, expiry_date, cargo_class "
        "FROM qnm.reinsurance_voyage WHERE container_count = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_voyage_daily: %d rows', len(frame))
    return frame


def load_reinsurance_voyage_open(conn, cargo_class: str) -> pd.DataFrame:
    """Read the reinsurance voyage rows for one cargo class and tidy the column types."""
    query = (
        "SELECT voyage_no, reinsurance_ref, created_ts, port_of_loading, expiry_date, cargo_class "
        "FROM qnm.reinsurance_voyage WHERE cargo_class = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_voyage_open: %d rows', len(frame))
    return frame


def load_reinsurance_voyage_daily_2(conn, container_count: int) -> pd.DataFrame:
    """Read the reinsurance voyage rows for one container count and tidy the column types."""
    query = (
        "SELECT voyage_no, reinsurance_ref, created_ts, port_of_loading, expiry_date, cargo_class "
        "FROM qnm.reinsurance_voyage WHERE container_count = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_voyage_daily_2: %d rows', len(frame))
    return frame


def load_reinsurance_voyage_period(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance voyage rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT voyage_no, reinsurance_ref, created_ts, port_of_loading, expiry_date, cargo_class "
        "FROM qnm.reinsurance_voyage WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_voyage_period: %d rows', len(frame))
    return frame


def load_reinsurance_voyage_period_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the reinsurance voyage rows for one created ts and tidy the column types."""
    query = (
        "SELECT voyage_no, reinsurance_ref, created_ts, port_of_loading, expiry_date, cargo_class "
        "FROM qnm.reinsurance_voyage WHERE created_ts = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_voyage_period_2: %d rows', len(frame))
    return frame


def is_reinsurance_voyage_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance voyage re-rates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_voyage_open_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the reinsurance voyage rows for one cargo class and tidy the column types."""
    query = (
        "SELECT voyage_no, reinsurance_ref, created_ts, port_of_loading, expiry_date, cargo_class "
        "FROM qnm.reinsurance_voyage WHERE cargo_class = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_voyage_open_2: %d rows', len(frame))
    return frame


def load_reinsurance_voyage_period_3(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the reinsurance voyage rows for one approved flag and tidy the column types."""
    query = (
        "SELECT voyage_no, reinsurance_ref, created_ts, port_of_loading, expiry_date, cargo_class "
        "FROM qnm.reinsurance_voyage WHERE approved_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_voyage_period_3: %d rows', len(frame))
    return frame


def load_reinsurance_voyage_open_3(conn, line_count: int) -> pd.DataFrame:
    """Read the reinsurance voyage rows for one line count and tidy the column types."""
    query = (
        "SELECT voyage_no, reinsurance_ref, created_ts, port_of_loading, expiry_date, cargo_class "
        "FROM qnm.reinsurance_voyage WHERE line_count = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_voyage_open_3: %d rows', len(frame))
    return frame


def is_reinsurance_voyage_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance voyage re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_voyage_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance voyage reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_voyage_open_4(conn, voyage_no: str) -> pd.DataFrame:
    """Read the reinsurance voyage rows for one voyage no and tidy the column types."""
    query = (
        "SELECT voyage_no, reinsurance_ref, created_ts, port_of_loading, expiry_date, cargo_class "
        "FROM qnm.reinsurance_voyage WHERE voyage_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_voyage_open_4: %d rows', len(frame))
    return frame


