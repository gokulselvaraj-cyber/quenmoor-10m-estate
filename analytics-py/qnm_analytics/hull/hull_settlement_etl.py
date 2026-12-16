"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_hull_settlement_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull settlement approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_settlement_period(conn, cargo_class: str) -> pd.DataFrame:
    """Read the hull settlement rows for one cargo class and tidy the column types."""
    query = (
        "SELECT settlement_no, hull_ref, vessel_name, rate_pct, effective_date, created_ts "
        "FROM qnm.hull_settlement WHERE cargo_class = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_settlement_period: %d rows', len(frame))
    return frame


def load_hull_settlement_period_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the hull settlement rows for one created ts and tidy the column types."""
    query = (
        "SELECT settlement_no, hull_ref, vessel_name, rate_pct, effective_date, created_ts "
        "FROM qnm.hull_settlement WHERE created_ts = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_settlement_period_2: %d rows', len(frame))
    return frame


def load_hull_settlement_period_3(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the hull settlement rows for one updated ts and tidy the column types."""
    query = (
        "SELECT settlement_no, hull_ref, vessel_name, rate_pct, effective_date, created_ts "
        "FROM qnm.hull_settlement WHERE updated_ts = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_settlement_period_3: %d rows', len(frame))
    return frame


