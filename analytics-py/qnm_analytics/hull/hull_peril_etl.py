"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_peril_period(conn, vessel_name: str) -> pd.DataFrame:
    """Read the hull peril rows for one vessel name and tidy the column types."""
    query = (
        "SELECT peril_no, hull_ref, container_count, created_ts, priority, quantity "
        "FROM qnm.hull_peril WHERE vessel_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_peril_period: %d rows', len(frame))
    return frame


def load_hull_peril_period_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the hull peril rows for one created ts and tidy the column types."""
    query = (
        "SELECT peril_no, hull_ref, container_count, created_ts, priority, quantity "
        "FROM qnm.hull_peril WHERE created_ts = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_peril_period_2: %d rows', len(frame))
    return frame


def is_hull_peril_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull peril reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_peril_delta(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the hull peril rows for one created ts and tidy the column types."""
    query = (
        "SELECT peril_no, hull_ref, container_count, created_ts, priority, quantity "
        "FROM qnm.hull_peril WHERE created_ts = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_peril_delta: %d rows', len(frame))
    return frame


def is_hull_peril_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull peril loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_peril_period_3(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull peril rows for one hull ref and tidy the column types."""
    query = (
        "SELECT peril_no, hull_ref, container_count, created_ts, priority, quantity "
        "FROM qnm.hull_peril WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_peril_period_3: %d rows', len(frame))
    return frame


def is_hull_peril_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull peril validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


