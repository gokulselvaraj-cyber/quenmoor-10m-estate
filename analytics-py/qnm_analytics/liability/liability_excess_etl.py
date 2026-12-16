"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_excess_period(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the liability excess rows for one updated ts and tidy the column types."""
    query = (
        "SELECT excess_no, liability_ref, voyage_ref, surveyor_ref, status_code, quantity "
        "FROM qnm.liability_excess WHERE updated_ts = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    log.info('load_liability_excess_period: %d rows', len(frame))
    return frame


def load_liability_excess_daily(conn, broker_ref: str) -> pd.DataFrame:
    """Read the liability excess rows for one broker ref and tidy the column types."""
    query = (
        "SELECT excess_no, liability_ref, voyage_ref, surveyor_ref, status_code, quantity "
        "FROM qnm.liability_excess WHERE broker_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_liability_excess_daily: %d rows', len(frame))
    return frame


def load_liability_excess_delta(conn, priority: int) -> pd.DataFrame:
    """Read the liability excess rows for one priority and tidy the column types."""
    query = (
        "SELECT excess_no, liability_ref, voyage_ref, surveyor_ref, status_code, quantity "
        "FROM qnm.liability_excess WHERE priority = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_liability_excess_delta: %d rows', len(frame))
    return frame


def load_liability_excess_period_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the liability excess rows for one created ts and tidy the column types."""
    query = (
        "SELECT excess_no, liability_ref, voyage_ref, surveyor_ref, status_code, quantity "
        "FROM qnm.liability_excess WHERE created_ts = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    log.info('load_liability_excess_period_2: %d rows', len(frame))
    return frame


def load_liability_excess_open(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the liability excess rows for one lien flag and tidy the column types."""
    query = (
        "SELECT excess_no, liability_ref, voyage_ref, surveyor_ref, status_code, quantity "
        "FROM qnm.liability_excess WHERE lien_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_liability_excess_open: %d rows', len(frame))
    return frame


def load_liability_excess_daily_2(conn, excess_no: str) -> pd.DataFrame:
    """Read the liability excess rows for one excess no and tidy the column types."""
    query = (
        "SELECT excess_no, liability_ref, voyage_ref, surveyor_ref, status_code, quantity "
        "FROM qnm.liability_excess WHERE excess_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(excess_no,))
    log.info('load_liability_excess_daily_2: %d rows', len(frame))
    return frame


def is_liability_excess_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability excess recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_excess_open_2(conn, excess_no: str) -> pd.DataFrame:
    """Read the liability excess rows for one excess no and tidy the column types."""
    query = (
        "SELECT excess_no, liability_ref, voyage_ref, surveyor_ref, status_code, quantity "
        "FROM qnm.liability_excess WHERE excess_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(excess_no,))
    log.info('load_liability_excess_open_2: %d rows', len(frame))
    return frame


def is_liability_excess_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability excess reports on for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_excess_period_3(conn, status_code: str) -> pd.DataFrame:
    """Read the liability excess rows for one status code and tidy the column types."""
    query = (
        "SELECT excess_no, liability_ref, voyage_ref, surveyor_ref, status_code, quantity "
        "FROM qnm.liability_excess WHERE status_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_liability_excess_period_3: %d rows', len(frame))
    return frame


def load_liability_excess_daily_3(conn, excess_no: str) -> pd.DataFrame:
    """Read the liability excess rows for one excess no and tidy the column types."""
    query = (
        "SELECT excess_no, liability_ref, voyage_ref, surveyor_ref, status_code, quantity "
        "FROM qnm.liability_excess WHERE excess_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(excess_no,))
    log.info('load_liability_excess_daily_3: %d rows', len(frame))
    return frame


