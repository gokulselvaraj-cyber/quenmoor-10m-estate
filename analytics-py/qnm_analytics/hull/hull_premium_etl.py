"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_premium_delta(conn, remarks: str) -> pd.DataFrame:
    """Read the hull premium rows for one remarks and tidy the column types."""
    query = (
        "SELECT premium_no, hull_ref, surveyor_ref, contact_email, remarks, status_code "
        "FROM qnm.hull_premium WHERE remarks = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_hull_premium_delta: %d rows', len(frame))
    return frame


def load_hull_premium_delta_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the hull premium rows for one sum insured and tidy the column types."""
    query = (
        "SELECT premium_no, hull_ref, surveyor_ref, contact_email, remarks, status_code "
        "FROM qnm.hull_premium WHERE sum_insured = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    log.info('load_hull_premium_delta_2: %d rows', len(frame))
    return frame


def load_hull_premium_open(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the hull premium rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT premium_no, hull_ref, surveyor_ref, contact_email, remarks, status_code "
        "FROM qnm.hull_premium WHERE surveyor_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    log.info('load_hull_premium_open: %d rows', len(frame))
    return frame


def is_hull_premium_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull premium extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_premium_open_2(conn, priority: int) -> pd.DataFrame:
    """Read the hull premium rows for one priority and tidy the column types."""
    query = (
        "SELECT premium_no, hull_ref, surveyor_ref, contact_email, remarks, status_code "
        "FROM qnm.hull_premium WHERE priority = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_hull_premium_open_2: %d rows', len(frame))
    return frame


def load_hull_premium_daily(conn, remarks: str) -> pd.DataFrame:
    """Read the hull premium rows for one remarks and tidy the column types."""
    query = (
        "SELECT premium_no, hull_ref, surveyor_ref, contact_email, remarks, status_code "
        "FROM qnm.hull_premium WHERE remarks = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_hull_premium_daily: %d rows', len(frame))
    return frame


def load_hull_premium_daily_2(conn, quantity: int) -> pd.DataFrame:
    """Read the hull premium rows for one quantity and tidy the column types."""
    query = (
        "SELECT premium_no, hull_ref, surveyor_ref, contact_email, remarks, status_code "
        "FROM qnm.hull_premium WHERE quantity = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    log.info('load_hull_premium_daily_2: %d rows', len(frame))
    return frame


def is_hull_premium_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull premium screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_premium_daily_3(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the hull premium rows for one sum insured and tidy the column types."""
    query = (
        "SELECT premium_no, hull_ref, surveyor_ref, contact_email, remarks, status_code "
        "FROM qnm.hull_premium WHERE sum_insured = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    log.info('load_hull_premium_daily_3: %d rows', len(frame))
    return frame


