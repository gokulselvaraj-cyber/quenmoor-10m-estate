"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_adjuster_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit adjuster archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_adjuster_daily(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit adjuster rows for one transit ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, transit_ref, reserve_amount, surveyor_ref, cargo_class, updated_ts "
        "FROM qnm.transit_adjuster WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_transit_adjuster_daily: %d rows', len(frame))
    return frame


def load_transit_adjuster_daily_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the transit adjuster rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, transit_ref, reserve_amount, surveyor_ref, cargo_class, updated_ts "
        "FROM qnm.transit_adjuster WHERE surveyor_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_transit_adjuster_daily_2: %d rows', len(frame))
    return frame


def is_transit_adjuster_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit adjuster enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_adjuster_delta(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the transit adjuster rows for one gross amount and tidy the column types."""
    query = (
        "SELECT adjuster_no, transit_ref, reserve_amount, surveyor_ref, cargo_class, updated_ts "
        "FROM qnm.transit_adjuster WHERE gross_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_transit_adjuster_delta: %d rows', len(frame))
    return frame


def load_transit_adjuster_period(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit adjuster rows for one transit ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, transit_ref, reserve_amount, surveyor_ref, cargo_class, updated_ts "
        "FROM qnm.transit_adjuster WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_transit_adjuster_period: %d rows', len(frame))
    return frame


def load_transit_adjuster_delta_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the transit adjuster rows for one expiry date and tidy the column types."""
    query = (
        "SELECT adjuster_no, transit_ref, reserve_amount, surveyor_ref, cargo_class, updated_ts "
        "FROM qnm.transit_adjuster WHERE expiry_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_transit_adjuster_delta_2: %d rows', len(frame))
    return frame


def is_transit_adjuster_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit adjuster reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_adjuster_daily_3(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the transit adjuster rows for one gross amount and tidy the column types."""
    query = (
        "SELECT adjuster_no, transit_ref, reserve_amount, surveyor_ref, cargo_class, updated_ts "
        "FROM qnm.transit_adjuster WHERE gross_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_transit_adjuster_daily_3: %d rows', len(frame))
    return frame


def load_transit_adjuster_daily_4(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the transit adjuster rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, transit_ref, reserve_amount, surveyor_ref, cargo_class, updated_ts "
        "FROM qnm.transit_adjuster WHERE surveyor_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_transit_adjuster_daily_4: %d rows', len(frame))
    return frame


def load_transit_adjuster_open(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the transit adjuster rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, transit_ref, reserve_amount, surveyor_ref, cargo_class, updated_ts "
        "FROM qnm.transit_adjuster WHERE surveyor_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_transit_adjuster_open: %d rows', len(frame))
    return frame


def load_transit_adjuster_open_2(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the transit adjuster rows for one updated ts and tidy the column types."""
    query = (
        "SELECT adjuster_no, transit_ref, reserve_amount, surveyor_ref, cargo_class, updated_ts "
        "FROM qnm.transit_adjuster WHERE updated_ts = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_transit_adjuster_open_2: %d rows', len(frame))
    return frame


