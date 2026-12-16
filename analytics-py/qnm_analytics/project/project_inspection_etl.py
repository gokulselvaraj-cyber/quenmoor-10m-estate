"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_inspection_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project inspection reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_inspection_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project inspection screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_inspection_daily(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the project inspection rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT inspection_no, project_ref, port_of_loading, status_code, cancelled_flag, expiry_date "
        "FROM qnm.project_inspection WHERE cancelled_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_inspection_daily: %d rows', len(frame))
    return frame


def load_project_inspection_delta(conn, country_code: str) -> pd.DataFrame:
    """Read the project inspection rows for one country code and tidy the column types."""
    query = (
        "SELECT inspection_no, project_ref, port_of_loading, status_code, cancelled_flag, expiry_date "
        "FROM qnm.project_inspection WHERE country_code = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_inspection_delta: %d rows', len(frame))
    return frame


def load_project_inspection_period(conn, broker_ref: str) -> pd.DataFrame:
    """Read the project inspection rows for one broker ref and tidy the column types."""
    query = (
        "SELECT inspection_no, project_ref, port_of_loading, status_code, cancelled_flag, expiry_date "
        "FROM qnm.project_inspection WHERE broker_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_inspection_period: %d rows', len(frame))
    return frame


def load_project_inspection_period_2(conn, country_code: str) -> pd.DataFrame:
    """Read the project inspection rows for one country code and tidy the column types."""
    query = (
        "SELECT inspection_no, project_ref, port_of_loading, status_code, cancelled_flag, expiry_date "
        "FROM qnm.project_inspection WHERE country_code = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_inspection_period_2: %d rows', len(frame))
    return frame


def load_project_inspection_delta_2(conn, status_code: str) -> pd.DataFrame:
    """Read the project inspection rows for one status code and tidy the column types."""
    query = (
        "SELECT inspection_no, project_ref, port_of_loading, status_code, cancelled_flag, expiry_date "
        "FROM qnm.project_inspection WHERE status_code = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_inspection_delta_2: %d rows', len(frame))
    return frame


def is_project_inspection_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project inspection extracts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_inspection_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project inspection reconciles once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_inspection_daily_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the project inspection rows for one expiry date and tidy the column types."""
    query = (
        "SELECT inspection_no, project_ref, port_of_loading, status_code, cancelled_flag, expiry_date "
        "FROM qnm.project_inspection WHERE expiry_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_inspection_daily_2: %d rows', len(frame))
    return frame


