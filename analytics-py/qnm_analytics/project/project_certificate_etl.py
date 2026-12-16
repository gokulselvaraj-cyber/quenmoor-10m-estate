"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_certificate_period(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the project certificate rows for one rate pct and tidy the column types."""
    query = (
        "SELECT certificate_no, project_ref, updated_ts, port_of_loading, priority, approved_flag "
        "FROM qnm.project_certificate WHERE rate_pct = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_project_certificate_period: %d rows', len(frame))
    return frame


def load_project_certificate_delta(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the project certificate rows for one updated ts and tidy the column types."""
    query = (
        "SELECT certificate_no, project_ref, updated_ts, port_of_loading, priority, approved_flag "
        "FROM qnm.project_certificate WHERE updated_ts = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_project_certificate_delta: %d rows', len(frame))
    return frame


def is_project_certificate_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project certificate reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_certificate_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project certificate reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_certificate_open(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the project certificate rows for one approved flag and tidy the column types."""
    query = (
        "SELECT certificate_no, project_ref, updated_ts, port_of_loading, priority, approved_flag "
        "FROM qnm.project_certificate WHERE approved_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_project_certificate_open: %d rows', len(frame))
    return frame


def load_project_certificate_daily(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the project certificate rows for one rate pct and tidy the column types."""
    query = (
        "SELECT certificate_no, project_ref, updated_ts, port_of_loading, priority, approved_flag "
        "FROM qnm.project_certificate WHERE rate_pct = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_project_certificate_daily: %d rows', len(frame))
    return frame


def load_project_certificate_delta_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the project certificate rows for one port of loading and tidy the column types."""
    query = (
        "SELECT certificate_no, project_ref, updated_ts, port_of_loading, priority, approved_flag "
        "FROM qnm.project_certificate WHERE port_of_loading = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_project_certificate_delta_2: %d rows', len(frame))
    return frame


def load_project_certificate_delta_3(conn, certificate_no: str) -> pd.DataFrame:
    """Read the project certificate rows for one certificate no and tidy the column types."""
    query = (
        "SELECT certificate_no, project_ref, updated_ts, port_of_loading, priority, approved_flag "
        "FROM qnm.project_certificate WHERE certificate_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(certificate_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_project_certificate_delta_3: %d rows', len(frame))
    return frame


def is_project_certificate_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project certificate screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_certificate_period_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the project certificate rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT certificate_no, project_ref, updated_ts, port_of_loading, priority, approved_flag "
        "FROM qnm.project_certificate WHERE gross_weight_kg = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_project_certificate_period_2: %d rows', len(frame))
    return frame


def load_project_certificate_daily_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the project certificate rows for one rate pct and tidy the column types."""
    query = (
        "SELECT certificate_no, project_ref, updated_ts, port_of_loading, priority, approved_flag "
        "FROM qnm.project_certificate WHERE rate_pct = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_project_certificate_daily_2: %d rows', len(frame))
    return frame


