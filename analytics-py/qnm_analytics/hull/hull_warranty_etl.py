"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_hull_warranty_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull warranty flags before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_warranty_period(conn, container_count: int) -> pd.DataFrame:
    """Read the hull warranty rows for one container count and tidy the column types."""
    query = (
        "SELECT warranty_no, hull_ref, rate_pct, status_code, priority, container_count "
        "FROM qnm.hull_warranty WHERE container_count = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_warranty_period: %d rows', len(frame))
    return frame


def load_hull_warranty_daily(conn, priority: int) -> pd.DataFrame:
    """Read the hull warranty rows for one priority and tidy the column types."""
    query = (
        "SELECT warranty_no, hull_ref, rate_pct, status_code, priority, container_count "
        "FROM qnm.hull_warranty WHERE priority = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_warranty_daily: %d rows', len(frame))
    return frame


def load_hull_warranty_period_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the hull warranty rows for one rate pct and tidy the column types."""
    query = (
        "SELECT warranty_no, hull_ref, rate_pct, status_code, priority, container_count "
        "FROM qnm.hull_warranty WHERE rate_pct = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_warranty_period_2: %d rows', len(frame))
    return frame


def load_hull_warranty_period_3(conn, priority: int) -> pd.DataFrame:
    """Read the hull warranty rows for one priority and tidy the column types."""
    query = (
        "SELECT warranty_no, hull_ref, rate_pct, status_code, priority, container_count "
        "FROM qnm.hull_warranty WHERE priority = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_warranty_period_3: %d rows', len(frame))
    return frame


def load_hull_warranty_daily_2(conn, status_code: str) -> pd.DataFrame:
    """Read the hull warranty rows for one status code and tidy the column types."""
    query = (
        "SELECT warranty_no, hull_ref, rate_pct, status_code, priority, container_count "
        "FROM qnm.hull_warranty WHERE status_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_warranty_daily_2: %d rows', len(frame))
    return frame


def load_hull_warranty_open(conn, priority: int) -> pd.DataFrame:
    """Read the hull warranty rows for one priority and tidy the column types."""
    query = (
        "SELECT warranty_no, hull_ref, rate_pct, status_code, priority, container_count "
        "FROM qnm.hull_warranty WHERE priority = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_warranty_open: %d rows', len(frame))
    return frame


def load_hull_warranty_daily_3(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the hull warranty rows for one rate pct and tidy the column types."""
    query = (
        "SELECT warranty_no, hull_ref, rate_pct, status_code, priority, container_count "
        "FROM qnm.hull_warranty WHERE rate_pct = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_warranty_daily_3: %d rows', len(frame))
    return frame


def load_hull_warranty_delta(conn, insured_name: str) -> pd.DataFrame:
    """Read the hull warranty rows for one insured name and tidy the column types."""
    query = (
        "SELECT warranty_no, hull_ref, rate_pct, status_code, priority, container_count "
        "FROM qnm.hull_warranty WHERE insured_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_warranty_delta: %d rows', len(frame))
    return frame


def load_hull_warranty_delta_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the hull warranty rows for one insured name and tidy the column types."""
    query = (
        "SELECT warranty_no, hull_ref, rate_pct, status_code, priority, container_count "
        "FROM qnm.hull_warranty WHERE insured_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_warranty_delta_2: %d rows', len(frame))
    return frame


def load_hull_warranty_daily_4(conn, vessel_name: str) -> pd.DataFrame:
    """Read the hull warranty rows for one vessel name and tidy the column types."""
    query = (
        "SELECT warranty_no, hull_ref, rate_pct, status_code, priority, container_count "
        "FROM qnm.hull_warranty WHERE vessel_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_warranty_daily_4: %d rows', len(frame))
    return frame


def load_hull_warranty_daily_5(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull warranty rows for one hull ref and tidy the column types."""
    query = (
        "SELECT warranty_no, hull_ref, rate_pct, status_code, priority, container_count "
        "FROM qnm.hull_warranty WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_warranty_daily_5: %d rows', len(frame))
    return frame


def load_hull_warranty_daily_6(conn, contact_email: str) -> pd.DataFrame:
    """Read the hull warranty rows for one contact email and tidy the column types."""
    query = (
        "SELECT warranty_no, hull_ref, rate_pct, status_code, priority, container_count "
        "FROM qnm.hull_warranty WHERE contact_email = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_hull_warranty_daily_6: %d rows', len(frame))
    return frame


