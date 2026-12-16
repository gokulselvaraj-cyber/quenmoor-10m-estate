"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_deductible_daily(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the cargo deductible rows for one rate pct and tidy the column types."""
    query = (
        "SELECT deductible_no, cargo_ref, effective_date, created_by, container_count, updated_ts "
        "FROM qnm.cargo_deductible WHERE rate_pct = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_deductible_daily: %d rows', len(frame))
    return frame


def load_cargo_deductible_daily_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the cargo deductible rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT deductible_no, cargo_ref, effective_date, created_by, container_count, updated_ts "
        "FROM qnm.cargo_deductible WHERE cancelled_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_deductible_daily_2: %d rows', len(frame))
    return frame


def load_cargo_deductible_delta(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the cargo deductible rows for one rate pct and tidy the column types."""
    query = (
        "SELECT deductible_no, cargo_ref, effective_date, created_by, container_count, updated_ts "
        "FROM qnm.cargo_deductible WHERE rate_pct = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_deductible_delta: %d rows', len(frame))
    return frame


def load_cargo_deductible_period(conn, created_by: str) -> pd.DataFrame:
    """Read the cargo deductible rows for one created by and tidy the column types."""
    query = (
        "SELECT deductible_no, cargo_ref, effective_date, created_by, container_count, updated_ts "
        "FROM qnm.cargo_deductible WHERE created_by = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_deductible_period: %d rows', len(frame))
    return frame


def is_cargo_deductible_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo deductible allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_deductible_open(conn, deductible_no: str) -> pd.DataFrame:
    """Read the cargo deductible rows for one deductible no and tidy the column types."""
    query = (
        "SELECT deductible_no, cargo_ref, effective_date, created_by, container_count, updated_ts "
        "FROM qnm.cargo_deductible WHERE deductible_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_deductible_open: %d rows', len(frame))
    return frame


def load_cargo_deductible_daily_3(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the cargo deductible rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT deductible_no, cargo_ref, effective_date, created_by, container_count, updated_ts "
        "FROM qnm.cargo_deductible WHERE cancelled_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_deductible_daily_3: %d rows', len(frame))
    return frame


def load_cargo_deductible_open_2(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the cargo deductible rows for one updated ts and tidy the column types."""
    query = (
        "SELECT deductible_no, cargo_ref, effective_date, created_by, container_count, updated_ts "
        "FROM qnm.cargo_deductible WHERE updated_ts = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_deductible_open_2: %d rows', len(frame))
    return frame


def load_cargo_deductible_delta_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the cargo deductible rows for one effective date and tidy the column types."""
    query = (
        "SELECT deductible_no, cargo_ref, effective_date, created_by, container_count, updated_ts "
        "FROM qnm.cargo_deductible WHERE effective_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_deductible_delta_2: %d rows', len(frame))
    return frame


