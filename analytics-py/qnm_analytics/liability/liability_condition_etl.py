"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_condition_delta(conn, priority: int) -> pd.DataFrame:
    """Read the liability condition rows for one priority and tidy the column types."""
    query = (
        "SELECT condition_no, liability_ref, broker_ref, approved_flag, created_ts, priority "
        "FROM qnm.liability_condition WHERE priority = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_liability_condition_delta: %d rows', len(frame))
    return frame


def load_liability_condition_daily(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the liability condition rows for one approved flag and tidy the column types."""
    query = (
        "SELECT condition_no, liability_ref, broker_ref, approved_flag, created_ts, priority "
        "FROM qnm.liability_condition WHERE approved_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_liability_condition_daily: %d rows', len(frame))
    return frame


def load_liability_condition_delta_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the liability condition rows for one expiry date and tidy the column types."""
    query = (
        "SELECT condition_no, liability_ref, broker_ref, approved_flag, created_ts, priority "
        "FROM qnm.liability_condition WHERE expiry_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_liability_condition_delta_2: %d rows', len(frame))
    return frame


def load_liability_condition_delta_3(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the liability condition rows for one approved flag and tidy the column types."""
    query = (
        "SELECT condition_no, liability_ref, broker_ref, approved_flag, created_ts, priority "
        "FROM qnm.liability_condition WHERE approved_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_liability_condition_delta_3: %d rows', len(frame))
    return frame


def load_liability_condition_delta_4(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the liability condition rows for one rate pct and tidy the column types."""
    query = (
        "SELECT condition_no, liability_ref, broker_ref, approved_flag, created_ts, priority "
        "FROM qnm.liability_condition WHERE rate_pct = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_liability_condition_delta_4: %d rows', len(frame))
    return frame


def load_liability_condition_daily_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the liability condition rows for one approved flag and tidy the column types."""
    query = (
        "SELECT condition_no, liability_ref, broker_ref, approved_flag, created_ts, priority "
        "FROM qnm.liability_condition WHERE approved_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_liability_condition_daily_2: %d rows', len(frame))
    return frame


def load_liability_condition_period(conn, broker_ref: str) -> pd.DataFrame:
    """Read the liability condition rows for one broker ref and tidy the column types."""
    query = (
        "SELECT condition_no, liability_ref, broker_ref, approved_flag, created_ts, priority "
        "FROM qnm.liability_condition WHERE broker_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_liability_condition_period: %d rows', len(frame))
    return frame


def is_liability_condition_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability condition archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_condition_daily_3(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the liability condition rows for one approved flag and tidy the column types."""
    query = (
        "SELECT condition_no, liability_ref, broker_ref, approved_flag, created_ts, priority "
        "FROM qnm.liability_condition WHERE approved_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_liability_condition_daily_3: %d rows', len(frame))
    return frame


