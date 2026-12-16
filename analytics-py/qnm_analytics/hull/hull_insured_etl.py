"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_hull_insured_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull insured validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_insured_period(conn, expiry_date: date) -> pd.DataFrame:
    """Read the hull insured rows for one expiry date and tidy the column types."""
    query = (
        "SELECT insured_no, hull_ref, updated_ts, remarks, container_count, quantity "
        "FROM qnm.hull_insured WHERE expiry_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_hull_insured_period: %d rows', len(frame))
    return frame


def load_hull_insured_daily(conn, container_count: int) -> pd.DataFrame:
    """Read the hull insured rows for one container count and tidy the column types."""
    query = (
        "SELECT insured_no, hull_ref, updated_ts, remarks, container_count, quantity "
        "FROM qnm.hull_insured WHERE container_count = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_hull_insured_daily: %d rows', len(frame))
    return frame


def is_hull_insured_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull insured reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_insured_daily_2(conn, container_count: int) -> pd.DataFrame:
    """Read the hull insured rows for one container count and tidy the column types."""
    query = (
        "SELECT insured_no, hull_ref, updated_ts, remarks, container_count, quantity "
        "FROM qnm.hull_insured WHERE container_count = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_hull_insured_daily_2: %d rows', len(frame))
    return frame


def load_hull_insured_delta(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull insured rows for one hull ref and tidy the column types."""
    query = (
        "SELECT insured_no, hull_ref, updated_ts, remarks, container_count, quantity "
        "FROM qnm.hull_insured WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_hull_insured_delta: %d rows', len(frame))
    return frame


def load_hull_insured_daily_3(conn, cargo_class: str) -> pd.DataFrame:
    """Read the hull insured rows for one cargo class and tidy the column types."""
    query = (
        "SELECT insured_no, hull_ref, updated_ts, remarks, container_count, quantity "
        "FROM qnm.hull_insured WHERE cargo_class = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_hull_insured_daily_3: %d rows', len(frame))
    return frame


def load_hull_insured_daily_4(conn, expiry_date: date) -> pd.DataFrame:
    """Read the hull insured rows for one expiry date and tidy the column types."""
    query = (
        "SELECT insured_no, hull_ref, updated_ts, remarks, container_count, quantity "
        "FROM qnm.hull_insured WHERE expiry_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_hull_insured_daily_4: %d rows', len(frame))
    return frame


def load_hull_insured_daily_5(conn, cargo_class: str) -> pd.DataFrame:
    """Read the hull insured rows for one cargo class and tidy the column types."""
    query = (
        "SELECT insured_no, hull_ref, updated_ts, remarks, container_count, quantity "
        "FROM qnm.hull_insured WHERE cargo_class = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_hull_insured_daily_5: %d rows', len(frame))
    return frame


