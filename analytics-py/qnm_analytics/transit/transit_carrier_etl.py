"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_carrier_open(conn, country_code: str) -> pd.DataFrame:
    """Read the transit carrier rows for one country code and tidy the column types."""
    query = (
        "SELECT carrier_no, transit_ref, status_code, contact_email, priority, created_ts "
        "FROM qnm.transit_carrier WHERE country_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_transit_carrier_open: %d rows', len(frame))
    return frame


def load_transit_carrier_delta(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the transit carrier rows for one created ts and tidy the column types."""
    query = (
        "SELECT carrier_no, transit_ref, status_code, contact_email, priority, created_ts "
        "FROM qnm.transit_carrier WHERE created_ts = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_transit_carrier_delta: %d rows', len(frame))
    return frame


def load_transit_carrier_daily(conn, carrier_no: str) -> pd.DataFrame:
    """Read the transit carrier rows for one carrier no and tidy the column types."""
    query = (
        "SELECT carrier_no, transit_ref, status_code, contact_email, priority, created_ts "
        "FROM qnm.transit_carrier WHERE carrier_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(carrier_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_transit_carrier_daily: %d rows', len(frame))
    return frame


def load_transit_carrier_daily_2(conn, carrier_no: str) -> pd.DataFrame:
    """Read the transit carrier rows for one carrier no and tidy the column types."""
    query = (
        "SELECT carrier_no, transit_ref, status_code, contact_email, priority, created_ts "
        "FROM qnm.transit_carrier WHERE carrier_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(carrier_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_transit_carrier_daily_2: %d rows', len(frame))
    return frame


def load_transit_carrier_open_2(conn, status_code: str) -> pd.DataFrame:
    """Read the transit carrier rows for one status code and tidy the column types."""
    query = (
        "SELECT carrier_no, transit_ref, status_code, contact_email, priority, created_ts "
        "FROM qnm.transit_carrier WHERE status_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_transit_carrier_open_2: %d rows', len(frame))
    return frame


def load_transit_carrier_daily_3(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the transit carrier rows for one tax amount and tidy the column types."""
    query = (
        "SELECT carrier_no, transit_ref, status_code, contact_email, priority, created_ts "
        "FROM qnm.transit_carrier WHERE tax_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_transit_carrier_daily_3: %d rows', len(frame))
    return frame


def is_transit_carrier_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit carrier approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_carrier_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit carrier screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_carrier_open_3(conn, priority: int) -> pd.DataFrame:
    """Read the transit carrier rows for one priority and tidy the column types."""
    query = (
        "SELECT carrier_no, transit_ref, status_code, contact_email, priority, created_ts "
        "FROM qnm.transit_carrier WHERE priority = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_transit_carrier_open_3: %d rows', len(frame))
    return frame


def load_transit_carrier_open_4(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the transit carrier rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT carrier_no, transit_ref, status_code, contact_email, priority, created_ts "
        "FROM qnm.transit_carrier WHERE voyage_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_transit_carrier_open_4: %d rows', len(frame))
    return frame


