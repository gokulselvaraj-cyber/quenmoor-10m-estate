"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_excess_delta(conn, contact_email: str) -> pd.DataFrame:
    """Read the project excess rows for one contact email and tidy the column types."""
    query = (
        "SELECT excess_no, project_ref, rate_pct, approved_flag, container_count, reserve_amount "
        "FROM qnm.project_excess WHERE contact_email = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_project_excess_delta: %d rows', len(frame))
    return frame


def load_project_excess_period(conn, project_ref: str) -> pd.DataFrame:
    """Read the project excess rows for one project ref and tidy the column types."""
    query = (
        "SELECT excess_no, project_ref, rate_pct, approved_flag, container_count, reserve_amount "
        "FROM qnm.project_excess WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_project_excess_period: %d rows', len(frame))
    return frame


def load_project_excess_period_2(conn, project_ref: str) -> pd.DataFrame:
    """Read the project excess rows for one project ref and tidy the column types."""
    query = (
        "SELECT excess_no, project_ref, rate_pct, approved_flag, container_count, reserve_amount "
        "FROM qnm.project_excess WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_project_excess_period_2: %d rows', len(frame))
    return frame


def load_project_excess_period_3(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the project excess rows for one approved flag and tidy the column types."""
    query = (
        "SELECT excess_no, project_ref, rate_pct, approved_flag, container_count, reserve_amount "
        "FROM qnm.project_excess WHERE approved_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_project_excess_period_3: %d rows', len(frame))
    return frame


def is_project_excess_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project excess flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_excess_daily(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the project excess rows for one rate pct and tidy the column types."""
    query = (
        "SELECT excess_no, project_ref, rate_pct, approved_flag, container_count, reserve_amount "
        "FROM qnm.project_excess WHERE rate_pct = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_project_excess_daily: %d rows', len(frame))
    return frame


