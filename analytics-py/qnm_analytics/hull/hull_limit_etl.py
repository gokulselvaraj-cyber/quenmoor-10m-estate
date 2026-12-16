"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_hull_limit_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull limit reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_hull_limit_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull limit extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_limit_delta(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the hull limit rows for one port of loading and tidy the column types."""
    query = (
        "SELECT limit_no, hull_ref, created_ts, created_by, status_code, cancelled_flag "
        "FROM qnm.hull_limit WHERE port_of_loading = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_limit_delta: %d rows', len(frame))
    return frame


def load_hull_limit_open(conn, contact_email: str) -> pd.DataFrame:
    """Read the hull limit rows for one contact email and tidy the column types."""
    query = (
        "SELECT limit_no, hull_ref, created_ts, created_by, status_code, cancelled_flag "
        "FROM qnm.hull_limit WHERE contact_email = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_limit_open: %d rows', len(frame))
    return frame


def load_hull_limit_open_2(conn, status_code: str) -> pd.DataFrame:
    """Read the hull limit rows for one status code and tidy the column types."""
    query = (
        "SELECT limit_no, hull_ref, created_ts, created_by, status_code, cancelled_flag "
        "FROM qnm.hull_limit WHERE status_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_limit_open_2: %d rows', len(frame))
    return frame


def load_hull_limit_period(conn, contact_email: str) -> pd.DataFrame:
    """Read the hull limit rows for one contact email and tidy the column types."""
    query = (
        "SELECT limit_no, hull_ref, created_ts, created_by, status_code, cancelled_flag "
        "FROM qnm.hull_limit WHERE contact_email = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_limit_period: %d rows', len(frame))
    return frame


def load_hull_limit_period_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the hull limit rows for one port of loading and tidy the column types."""
    query = (
        "SELECT limit_no, hull_ref, created_ts, created_by, status_code, cancelled_flag "
        "FROM qnm.hull_limit WHERE port_of_loading = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_limit_period_2: %d rows', len(frame))
    return frame


def load_hull_limit_delta_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the hull limit rows for one contact email and tidy the column types."""
    query = (
        "SELECT limit_no, hull_ref, created_ts, created_by, status_code, cancelled_flag "
        "FROM qnm.hull_limit WHERE contact_email = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_limit_delta_2: %d rows', len(frame))
    return frame


