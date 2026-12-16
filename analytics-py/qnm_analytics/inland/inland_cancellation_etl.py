"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_cancellation_delta(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the inland cancellation rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT cancellation_no, inland_ref, created_ts, insured_name, line_count, rate_pct "
        "FROM qnm.inland_cancellation WHERE cancelled_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_inland_cancellation_delta: %d rows', len(frame))
    return frame


def load_inland_cancellation_open(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the inland cancellation rows for one rate pct and tidy the column types."""
    query = (
        "SELECT cancellation_no, inland_ref, created_ts, insured_name, line_count, rate_pct "
        "FROM qnm.inland_cancellation WHERE rate_pct = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_inland_cancellation_open: %d rows', len(frame))
    return frame


def load_inland_cancellation_daily(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the inland cancellation rows for one rate pct and tidy the column types."""
    query = (
        "SELECT cancellation_no, inland_ref, created_ts, insured_name, line_count, rate_pct "
        "FROM qnm.inland_cancellation WHERE rate_pct = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_inland_cancellation_daily: %d rows', len(frame))
    return frame


def load_inland_cancellation_period(conn, contact_email: str) -> pd.DataFrame:
    """Read the inland cancellation rows for one contact email and tidy the column types."""
    query = (
        "SELECT cancellation_no, inland_ref, created_ts, insured_name, line_count, rate_pct "
        "FROM qnm.inland_cancellation WHERE contact_email = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_inland_cancellation_period: %d rows', len(frame))
    return frame


def is_inland_cancellation_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland cancellation allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_cancellation_delta_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the inland cancellation rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT cancellation_no, inland_ref, created_ts, insured_name, line_count, rate_pct "
        "FROM qnm.inland_cancellation WHERE gross_weight_kg = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_inland_cancellation_delta_2: %d rows', len(frame))
    return frame


def is_inland_cancellation_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland cancellation loads for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_cancellation_period_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the inland cancellation rows for one contact email and tidy the column types."""
    query = (
        "SELECT cancellation_no, inland_ref, created_ts, insured_name, line_count, rate_pct "
        "FROM qnm.inland_cancellation WHERE contact_email = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_inland_cancellation_period_2: %d rows', len(frame))
    return frame


def is_inland_cancellation_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland cancellation approves when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_cancellation_period_3(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the inland cancellation rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT cancellation_no, inland_ref, created_ts, insured_name, line_count, rate_pct "
        "FROM qnm.inland_cancellation WHERE cancelled_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_inland_cancellation_period_3: %d rows', len(frame))
    return frame


def load_inland_cancellation_daily_2(conn, cancellation_no: str) -> pd.DataFrame:
    """Read the inland cancellation rows for one cancellation no and tidy the column types."""
    query = (
        "SELECT cancellation_no, inland_ref, created_ts, insured_name, line_count, rate_pct "
        "FROM qnm.inland_cancellation WHERE cancellation_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancellation_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_inland_cancellation_daily_2: %d rows', len(frame))
    return frame


def is_inland_cancellation_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland cancellation reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_cancellation_open_2(conn, cancellation_no: str) -> pd.DataFrame:
    """Read the inland cancellation rows for one cancellation no and tidy the column types."""
    query = (
        "SELECT cancellation_no, inland_ref, created_ts, insured_name, line_count, rate_pct "
        "FROM qnm.inland_cancellation WHERE cancellation_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancellation_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_inland_cancellation_open_2: %d rows', len(frame))
    return frame


