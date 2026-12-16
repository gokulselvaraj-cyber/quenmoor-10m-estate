"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_retrocession_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project retrocession screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_retrocession_period(conn, vessel_name: str) -> pd.DataFrame:
    """Read the project retrocession rows for one vessel name and tidy the column types."""
    query = (
        "SELECT retrocession_no, project_ref, peril_code, rate_pct, cancelled_flag, expiry_date "
        "FROM qnm.project_retrocession WHERE vessel_name = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_retrocession_period: %d rows', len(frame))
    return frame


def load_project_retrocession_open(conn, project_ref: str) -> pd.DataFrame:
    """Read the project retrocession rows for one project ref and tidy the column types."""
    query = (
        "SELECT retrocession_no, project_ref, peril_code, rate_pct, cancelled_flag, expiry_date "
        "FROM qnm.project_retrocession WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_retrocession_open: %d rows', len(frame))
    return frame


def load_project_retrocession_daily(conn, vessel_name: str) -> pd.DataFrame:
    """Read the project retrocession rows for one vessel name and tidy the column types."""
    query = (
        "SELECT retrocession_no, project_ref, peril_code, rate_pct, cancelled_flag, expiry_date "
        "FROM qnm.project_retrocession WHERE vessel_name = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_retrocession_daily: %d rows', len(frame))
    return frame


def load_project_retrocession_daily_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the project retrocession rows for one approved flag and tidy the column types."""
    query = (
        "SELECT retrocession_no, project_ref, peril_code, rate_pct, cancelled_flag, expiry_date "
        "FROM qnm.project_retrocession WHERE approved_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_retrocession_daily_2: %d rows', len(frame))
    return frame


def load_project_retrocession_delta(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the project retrocession rows for one approved flag and tidy the column types."""
    query = (
        "SELECT retrocession_no, project_ref, peril_code, rate_pct, cancelled_flag, expiry_date "
        "FROM qnm.project_retrocession WHERE approved_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_retrocession_delta: %d rows', len(frame))
    return frame


def load_project_retrocession_period_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the project retrocession rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT retrocession_no, project_ref, peril_code, rate_pct, cancelled_flag, expiry_date "
        "FROM qnm.project_retrocession WHERE reserve_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_retrocession_period_2: %d rows', len(frame))
    return frame


def is_project_retrocession_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project retrocession reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_retrocession_period_3(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the project retrocession rows for one port of loading and tidy the column types."""
    query = (
        "SELECT retrocession_no, project_ref, peril_code, rate_pct, cancelled_flag, expiry_date "
        "FROM qnm.project_retrocession WHERE port_of_loading = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_retrocession_period_3: %d rows', len(frame))
    return frame


def load_project_retrocession_delta_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the project retrocession rows for one net amount and tidy the column types."""
    query = (
        "SELECT retrocession_no, project_ref, peril_code, rate_pct, cancelled_flag, expiry_date "
        "FROM qnm.project_retrocession WHERE net_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_retrocession_delta_2: %d rows', len(frame))
    return frame


def load_project_retrocession_period_4(conn, settlement_date: date) -> pd.DataFrame:
    """Read the project retrocession rows for one settlement date and tidy the column types."""
    query = (
        "SELECT retrocession_no, project_ref, peril_code, rate_pct, cancelled_flag, expiry_date "
        "FROM qnm.project_retrocession WHERE settlement_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_retrocession_period_4: %d rows', len(frame))
    return frame


def load_project_retrocession_open_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the project retrocession rows for one contact email and tidy the column types."""
    query = (
        "SELECT retrocession_no, project_ref, peril_code, rate_pct, cancelled_flag, expiry_date "
        "FROM qnm.project_retrocession WHERE contact_email = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_retrocession_open_2: %d rows', len(frame))
    return frame


def is_project_retrocession_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project retrocession allocates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


