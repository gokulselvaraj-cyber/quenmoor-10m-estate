"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_adjuster_delta(conn, status_code: str) -> pd.DataFrame:
    """Read the storage adjuster rows for one status code and tidy the column types."""
    query = (
        "SELECT adjuster_no, storage_ref, port_of_loading, lien_flag, cargo_class, rate_pct "
        "FROM qnm.storage_adjuster WHERE status_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_adjuster_delta: %d rows', len(frame))
    return frame


def load_storage_adjuster_daily(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the storage adjuster rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, storage_ref, port_of_loading, lien_flag, cargo_class, rate_pct "
        "FROM qnm.storage_adjuster WHERE voyage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_adjuster_daily: %d rows', len(frame))
    return frame


def load_storage_adjuster_delta_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the storage adjuster rows for one cargo class and tidy the column types."""
    query = (
        "SELECT adjuster_no, storage_ref, port_of_loading, lien_flag, cargo_class, rate_pct "
        "FROM qnm.storage_adjuster WHERE cargo_class = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_adjuster_delta_2: %d rows', len(frame))
    return frame


def load_storage_adjuster_daily_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the storage adjuster rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, storage_ref, port_of_loading, lien_flag, cargo_class, rate_pct "
        "FROM qnm.storage_adjuster WHERE voyage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_adjuster_daily_2: %d rows', len(frame))
    return frame


def load_storage_adjuster_open(conn, vessel_name: str) -> pd.DataFrame:
    """Read the storage adjuster rows for one vessel name and tidy the column types."""
    query = (
        "SELECT adjuster_no, storage_ref, port_of_loading, lien_flag, cargo_class, rate_pct "
        "FROM qnm.storage_adjuster WHERE vessel_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_adjuster_open: %d rows', len(frame))
    return frame


def is_storage_adjuster_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage adjuster archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_adjuster_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage adjuster validates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_adjuster_period(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the storage adjuster rows for one rate pct and tidy the column types."""
    query = (
        "SELECT adjuster_no, storage_ref, port_of_loading, lien_flag, cargo_class, rate_pct "
        "FROM qnm.storage_adjuster WHERE rate_pct = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_adjuster_period: %d rows', len(frame))
    return frame


def load_storage_adjuster_open_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the storage adjuster rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, storage_ref, port_of_loading, lien_flag, cargo_class, rate_pct "
        "FROM qnm.storage_adjuster WHERE voyage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_adjuster_open_2: %d rows', len(frame))
    return frame


