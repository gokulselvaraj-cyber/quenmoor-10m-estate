"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_condition_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit condition reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_condition_period(conn, status_code: str) -> pd.DataFrame:
    """Read the transit condition rows for one status code and tidy the column types."""
    query = (
        "SELECT condition_no, transit_ref, expiry_date, priority, status_code, country_code "
        "FROM qnm.transit_condition WHERE status_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_transit_condition_period: %d rows', len(frame))
    return frame


def is_transit_condition_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit condition posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_condition_open(conn, expiry_date: date) -> pd.DataFrame:
    """Read the transit condition rows for one expiry date and tidy the column types."""
    query = (
        "SELECT condition_no, transit_ref, expiry_date, priority, status_code, country_code "
        "FROM qnm.transit_condition WHERE expiry_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_transit_condition_open: %d rows', len(frame))
    return frame


def is_transit_condition_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit condition reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_condition_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit condition flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_condition_daily(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the transit condition rows for one updated ts and tidy the column types."""
    query = (
        "SELECT condition_no, transit_ref, expiry_date, priority, status_code, country_code "
        "FROM qnm.transit_condition WHERE updated_ts = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_transit_condition_daily: %d rows', len(frame))
    return frame


def load_transit_condition_open_2(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit condition rows for one transit ref and tidy the column types."""
    query = (
        "SELECT condition_no, transit_ref, expiry_date, priority, status_code, country_code "
        "FROM qnm.transit_condition WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_transit_condition_open_2: %d rows', len(frame))
    return frame


