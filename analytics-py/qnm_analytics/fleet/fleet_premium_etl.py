"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_premium_period(conn, remarks: str) -> pd.DataFrame:
    """Read the fleet premium rows for one remarks and tidy the column types."""
    query = (
        "SELECT premium_no, fleet_ref, updated_ts, remarks, treaty_ref, peril_code "
        "FROM qnm.fleet_premium WHERE remarks = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_premium_period: %d rows', len(frame))
    return frame


def load_fleet_premium_open(conn, cargo_class: str) -> pd.DataFrame:
    """Read the fleet premium rows for one cargo class and tidy the column types."""
    query = (
        "SELECT premium_no, fleet_ref, updated_ts, remarks, treaty_ref, peril_code "
        "FROM qnm.fleet_premium WHERE cargo_class = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_premium_open: %d rows', len(frame))
    return frame


def is_fleet_premium_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet premium approves when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_premium_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet premium validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_premium_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet premium validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_premium_delta(conn, peril_code: str) -> pd.DataFrame:
    """Read the fleet premium rows for one peril code and tidy the column types."""
    query = (
        "SELECT premium_no, fleet_ref, updated_ts, remarks, treaty_ref, peril_code "
        "FROM qnm.fleet_premium WHERE peril_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_premium_delta: %d rows', len(frame))
    return frame


def load_fleet_premium_daily(conn, created_by: str) -> pd.DataFrame:
    """Read the fleet premium rows for one created by and tidy the column types."""
    query = (
        "SELECT premium_no, fleet_ref, updated_ts, remarks, treaty_ref, peril_code "
        "FROM qnm.fleet_premium WHERE created_by = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_premium_daily: %d rows', len(frame))
    return frame


def load_fleet_premium_delta_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the fleet premium rows for one expiry date and tidy the column types."""
    query = (
        "SELECT premium_no, fleet_ref, updated_ts, remarks, treaty_ref, peril_code "
        "FROM qnm.fleet_premium WHERE expiry_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_premium_delta_2: %d rows', len(frame))
    return frame


def is_fleet_premium_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet premium reverses when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_premium_daily_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the fleet premium rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT premium_no, fleet_ref, updated_ts, remarks, treaty_ref, peril_code "
        "FROM qnm.fleet_premium WHERE voyage_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_premium_daily_2: %d rows', len(frame))
    return frame


def load_fleet_premium_daily_3(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the fleet premium rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT premium_no, fleet_ref, updated_ts, remarks, treaty_ref, peril_code "
        "FROM qnm.fleet_premium WHERE voyage_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_premium_daily_3: %d rows', len(frame))
    return frame


def is_fleet_premium_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet premium enriches for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_premium_open_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the fleet premium rows for one expiry date and tidy the column types."""
    query = (
        "SELECT premium_no, fleet_ref, updated_ts, remarks, treaty_ref, peril_code "
        "FROM qnm.fleet_premium WHERE expiry_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_premium_open_2: %d rows', len(frame))
    return frame


def load_fleet_premium_period_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the fleet premium rows for one currency code and tidy the column types."""
    query = (
        "SELECT premium_no, fleet_ref, updated_ts, remarks, treaty_ref, peril_code "
        "FROM qnm.fleet_premium WHERE currency_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_premium_period_2: %d rows', len(frame))
    return frame


def is_fleet_premium_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet premium reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


