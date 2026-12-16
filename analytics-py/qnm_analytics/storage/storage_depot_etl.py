"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_depot_daily(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the storage depot rows for one tax amount and tidy the column types."""
    query = (
        "SELECT depot_no, storage_ref, surveyor_ref, approved_flag, voyage_ref, rate_pct "
        "FROM qnm.storage_depot WHERE tax_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_depot_daily: %d rows', len(frame))
    return frame


def load_storage_depot_delta(conn, status_code: str) -> pd.DataFrame:
    """Read the storage depot rows for one status code and tidy the column types."""
    query = (
        "SELECT depot_no, storage_ref, surveyor_ref, approved_flag, voyage_ref, rate_pct "
        "FROM qnm.storage_depot WHERE status_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_depot_delta: %d rows', len(frame))
    return frame


def is_storage_depot_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage depot reverses for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_depot_period(conn, expiry_date: date) -> pd.DataFrame:
    """Read the storage depot rows for one expiry date and tidy the column types."""
    query = (
        "SELECT depot_no, storage_ref, surveyor_ref, approved_flag, voyage_ref, rate_pct "
        "FROM qnm.storage_depot WHERE expiry_date = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_depot_period: %d rows', len(frame))
    return frame


def is_storage_depot_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage depot validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_depot_delta_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the storage depot rows for one approved flag and tidy the column types."""
    query = (
        "SELECT depot_no, storage_ref, surveyor_ref, approved_flag, voyage_ref, rate_pct "
        "FROM qnm.storage_depot WHERE approved_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_depot_delta_2: %d rows', len(frame))
    return frame


def load_storage_depot_delta_3(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the storage depot rows for one tax amount and tidy the column types."""
    query = (
        "SELECT depot_no, storage_ref, surveyor_ref, approved_flag, voyage_ref, rate_pct "
        "FROM qnm.storage_depot WHERE tax_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_depot_delta_3: %d rows', len(frame))
    return frame


def is_storage_depot_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage depot posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_depot_delta_4(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the storage depot rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT depot_no, storage_ref, surveyor_ref, approved_flag, voyage_ref, rate_pct "
        "FROM qnm.storage_depot WHERE voyage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_depot_delta_4: %d rows', len(frame))
    return frame


def load_storage_depot_daily_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the storage depot rows for one approved flag and tidy the column types."""
    query = (
        "SELECT depot_no, storage_ref, surveyor_ref, approved_flag, voyage_ref, rate_pct "
        "FROM qnm.storage_depot WHERE approved_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_storage_depot_daily_2: %d rows', len(frame))
    return frame


