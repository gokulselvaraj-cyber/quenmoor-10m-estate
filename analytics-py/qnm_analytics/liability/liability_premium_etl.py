"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_premium_delta(conn, created_by: str) -> pd.DataFrame:
    """Read the liability premium rows for one created by and tidy the column types."""
    query = (
        "SELECT premium_no, liability_ref, treaty_ref, priority, port_of_loading, voyage_ref "
        "FROM qnm.liability_premium WHERE created_by = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_liability_premium_delta: %d rows', len(frame))
    return frame


def is_liability_premium_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability premium reverses when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_premium_daily(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the liability premium rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT premium_no, liability_ref, treaty_ref, priority, port_of_loading, voyage_ref "
        "FROM qnm.liability_premium WHERE cancelled_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_liability_premium_daily: %d rows', len(frame))
    return frame


def load_liability_premium_open(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the liability premium rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT premium_no, liability_ref, treaty_ref, priority, port_of_loading, voyage_ref "
        "FROM qnm.liability_premium WHERE cancelled_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_liability_premium_open: %d rows', len(frame))
    return frame


def load_liability_premium_delta_2(conn, line_count: int) -> pd.DataFrame:
    """Read the liability premium rows for one line count and tidy the column types."""
    query = (
        "SELECT premium_no, liability_ref, treaty_ref, priority, port_of_loading, voyage_ref "
        "FROM qnm.liability_premium WHERE line_count = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_liability_premium_delta_2: %d rows', len(frame))
    return frame


def is_liability_premium_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability premium reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_premium_open_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the liability premium rows for one port of loading and tidy the column types."""
    query = (
        "SELECT premium_no, liability_ref, treaty_ref, priority, port_of_loading, voyage_ref "
        "FROM qnm.liability_premium WHERE port_of_loading = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_liability_premium_open_2: %d rows', len(frame))
    return frame


def load_liability_premium_period(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the liability premium rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT premium_no, liability_ref, treaty_ref, priority, port_of_loading, voyage_ref "
        "FROM qnm.liability_premium WHERE treaty_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_liability_premium_period: %d rows', len(frame))
    return frame


def load_liability_premium_open_3(conn, contact_email: str) -> pd.DataFrame:
    """Read the liability premium rows for one contact email and tidy the column types."""
    query = (
        "SELECT premium_no, liability_ref, treaty_ref, priority, port_of_loading, voyage_ref "
        "FROM qnm.liability_premium WHERE contact_email = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_liability_premium_open_3: %d rows', len(frame))
    return frame


def is_liability_premium_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability premium approves when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_premium_delta_3(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the liability premium rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT premium_no, liability_ref, treaty_ref, priority, port_of_loading, voyage_ref "
        "FROM qnm.liability_premium WHERE cancelled_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    log.info('load_liability_premium_delta_3: %d rows', len(frame))
    return frame


