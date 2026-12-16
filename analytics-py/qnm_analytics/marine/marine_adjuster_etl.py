"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_adjuster_open(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the marine adjuster rows for one created ts and tidy the column types."""
    query = (
        "SELECT adjuster_no, marine_ref, container_count, created_ts, treaty_ref, surveyor_ref "
        "FROM qnm.marine_adjuster WHERE created_ts = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_marine_adjuster_open: %d rows', len(frame))
    return frame


def is_marine_adjuster_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine adjuster enriches when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_adjuster_daily(conn, container_count: int) -> pd.DataFrame:
    """Read the marine adjuster rows for one container count and tidy the column types."""
    query = (
        "SELECT adjuster_no, marine_ref, container_count, created_ts, treaty_ref, surveyor_ref "
        "FROM qnm.marine_adjuster WHERE container_count = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_marine_adjuster_daily: %d rows', len(frame))
    return frame


def is_marine_adjuster_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine adjuster posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_adjuster_delta(conn, adjuster_no: str) -> pd.DataFrame:
    """Read the marine adjuster rows for one adjuster no and tidy the column types."""
    query = (
        "SELECT adjuster_no, marine_ref, container_count, created_ts, treaty_ref, surveyor_ref "
        "FROM qnm.marine_adjuster WHERE adjuster_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(adjuster_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_marine_adjuster_delta: %d rows', len(frame))
    return frame


def load_marine_adjuster_period(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the marine adjuster rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, marine_ref, container_count, created_ts, treaty_ref, surveyor_ref "
        "FROM qnm.marine_adjuster WHERE treaty_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_marine_adjuster_period: %d rows', len(frame))
    return frame


def load_marine_adjuster_daily_2(conn, container_count: int) -> pd.DataFrame:
    """Read the marine adjuster rows for one container count and tidy the column types."""
    query = (
        "SELECT adjuster_no, marine_ref, container_count, created_ts, treaty_ref, surveyor_ref "
        "FROM qnm.marine_adjuster WHERE container_count = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_marine_adjuster_daily_2: %d rows', len(frame))
    return frame


def is_marine_adjuster_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine adjuster flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_adjuster_period_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the marine adjuster rows for one rate pct and tidy the column types."""
    query = (
        "SELECT adjuster_no, marine_ref, container_count, created_ts, treaty_ref, surveyor_ref "
        "FROM qnm.marine_adjuster WHERE rate_pct = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_marine_adjuster_period_2: %d rows', len(frame))
    return frame


def load_marine_adjuster_delta_2(conn, priority: int) -> pd.DataFrame:
    """Read the marine adjuster rows for one priority and tidy the column types."""
    query = (
        "SELECT adjuster_no, marine_ref, container_count, created_ts, treaty_ref, surveyor_ref "
        "FROM qnm.marine_adjuster WHERE priority = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_marine_adjuster_delta_2: %d rows', len(frame))
    return frame


def load_marine_adjuster_delta_3(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the marine adjuster rows for one created ts and tidy the column types."""
    query = (
        "SELECT adjuster_no, marine_ref, container_count, created_ts, treaty_ref, surveyor_ref "
        "FROM qnm.marine_adjuster WHERE created_ts = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_marine_adjuster_delta_3: %d rows', len(frame))
    return frame


def load_marine_adjuster_period_3(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the marine adjuster rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, marine_ref, container_count, created_ts, treaty_ref, surveyor_ref "
        "FROM qnm.marine_adjuster WHERE surveyor_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_marine_adjuster_period_3: %d rows', len(frame))
    return frame


def is_marine_adjuster_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine adjuster recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


