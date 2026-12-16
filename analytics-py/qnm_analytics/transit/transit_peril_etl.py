"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_peril_period(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the transit peril rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT peril_no, transit_ref, created_by, port_of_loading, peril_code, approved_flag "
        "FROM qnm.transit_peril WHERE voyage_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_transit_peril_period: %d rows', len(frame))
    return frame


def is_transit_peril_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit peril loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_peril_daily(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the transit peril rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT peril_no, transit_ref, created_by, port_of_loading, peril_code, approved_flag "
        "FROM qnm.transit_peril WHERE voyage_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_transit_peril_daily: %d rows', len(frame))
    return frame


def load_transit_peril_daily_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the transit peril rows for one port of loading and tidy the column types."""
    query = (
        "SELECT peril_no, transit_ref, created_by, port_of_loading, peril_code, approved_flag "
        "FROM qnm.transit_peril WHERE port_of_loading = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_transit_peril_daily_2: %d rows', len(frame))
    return frame


def is_transit_peril_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit peril allocates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_peril_daily_3(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit peril rows for one transit ref and tidy the column types."""
    query = (
        "SELECT peril_no, transit_ref, created_by, port_of_loading, peril_code, approved_flag "
        "FROM qnm.transit_peril WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    log.info('load_transit_peril_daily_3: %d rows', len(frame))
    return frame


def load_transit_peril_period_2(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit peril rows for one transit ref and tidy the column types."""
    query = (
        "SELECT peril_no, transit_ref, created_by, port_of_loading, peril_code, approved_flag "
        "FROM qnm.transit_peril WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    log.info('load_transit_peril_period_2: %d rows', len(frame))
    return frame


def is_transit_peril_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit peril recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_peril_period_3(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the transit peril rows for one approved flag and tidy the column types."""
    query = (
        "SELECT peril_no, transit_ref, created_by, port_of_loading, peril_code, approved_flag "
        "FROM qnm.transit_peril WHERE approved_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    log.info('load_transit_peril_period_3: %d rows', len(frame))
    return frame


def is_transit_peril_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit peril screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_peril_delta(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the transit peril rows for one port of loading and tidy the column types."""
    query = (
        "SELECT peril_no, transit_ref, created_by, port_of_loading, peril_code, approved_flag "
        "FROM qnm.transit_peril WHERE port_of_loading = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_transit_peril_delta: %d rows', len(frame))
    return frame


def load_transit_peril_delta_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the transit peril rows for one cargo class and tidy the column types."""
    query = (
        "SELECT peril_no, transit_ref, created_by, port_of_loading, peril_code, approved_flag "
        "FROM qnm.transit_peril WHERE cargo_class = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    log.info('load_transit_peril_delta_2: %d rows', len(frame))
    return frame


