"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_reserve_open(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the project reserve rows for one updated ts and tidy the column types."""
    query = (
        "SELECT reserve_no, project_ref, container_count, created_ts, gross_amount, quantity "
        "FROM qnm.project_reserve WHERE updated_ts = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_reserve_open: %d rows', len(frame))
    return frame


def load_project_reserve_period(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the project reserve rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT reserve_no, project_ref, container_count, created_ts, gross_amount, quantity "
        "FROM qnm.project_reserve WHERE cancelled_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_reserve_period: %d rows', len(frame))
    return frame


def load_project_reserve_period_2(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the project reserve rows for one updated ts and tidy the column types."""
    query = (
        "SELECT reserve_no, project_ref, container_count, created_ts, gross_amount, quantity "
        "FROM qnm.project_reserve WHERE updated_ts = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_reserve_period_2: %d rows', len(frame))
    return frame


def load_project_reserve_daily(conn, broker_ref: str) -> pd.DataFrame:
    """Read the project reserve rows for one broker ref and tidy the column types."""
    query = (
        "SELECT reserve_no, project_ref, container_count, created_ts, gross_amount, quantity "
        "FROM qnm.project_reserve WHERE broker_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_reserve_daily: %d rows', len(frame))
    return frame


def load_project_reserve_delta(conn, reserve_no: str) -> pd.DataFrame:
    """Read the project reserve rows for one reserve no and tidy the column types."""
    query = (
        "SELECT reserve_no, project_ref, container_count, created_ts, gross_amount, quantity "
        "FROM qnm.project_reserve WHERE reserve_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_reserve_delta: %d rows', len(frame))
    return frame


def load_project_reserve_daily_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the project reserve rows for one net amount and tidy the column types."""
    query = (
        "SELECT reserve_no, project_ref, container_count, created_ts, gross_amount, quantity "
        "FROM qnm.project_reserve WHERE net_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_reserve_daily_2: %d rows', len(frame))
    return frame


def load_project_reserve_period_3(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the project reserve rows for one gross amount and tidy the column types."""
    query = (
        "SELECT reserve_no, project_ref, container_count, created_ts, gross_amount, quantity "
        "FROM qnm.project_reserve WHERE gross_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_reserve_period_3: %d rows', len(frame))
    return frame


def load_project_reserve_delta_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the project reserve rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT reserve_no, project_ref, container_count, created_ts, gross_amount, quantity "
        "FROM qnm.project_reserve WHERE cancelled_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_reserve_delta_2: %d rows', len(frame))
    return frame


def is_project_reserve_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project reserve flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_reserve_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project reserve enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_reserve_open_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the project reserve rows for one effective date and tidy the column types."""
    query = (
        "SELECT reserve_no, project_ref, container_count, created_ts, gross_amount, quantity "
        "FROM qnm.project_reserve WHERE effective_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_reserve_open_2: %d rows', len(frame))
    return frame


def load_project_reserve_delta_3(conn, container_count: int) -> pd.DataFrame:
    """Read the project reserve rows for one container count and tidy the column types."""
    query = (
        "SELECT reserve_no, project_ref, container_count, created_ts, gross_amount, quantity "
        "FROM qnm.project_reserve WHERE container_count = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_project_reserve_delta_3: %d rows', len(frame))
    return frame


