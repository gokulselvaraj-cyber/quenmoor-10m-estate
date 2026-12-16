"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_voyage_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland voyage recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_voyage_daily(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the inland voyage rows for one port of loading and tidy the column types."""
    query = (
        "SELECT voyage_no, inland_ref, net_amount, cancelled_flag, remarks, line_count "
        "FROM qnm.inland_voyage WHERE port_of_loading = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_voyage_daily: %d rows', len(frame))
    return frame


def load_inland_voyage_period(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the inland voyage rows for one port of loading and tidy the column types."""
    query = (
        "SELECT voyage_no, inland_ref, net_amount, cancelled_flag, remarks, line_count "
        "FROM qnm.inland_voyage WHERE port_of_loading = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_voyage_period: %d rows', len(frame))
    return frame


def load_inland_voyage_period_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the inland voyage rows for one net amount and tidy the column types."""
    query = (
        "SELECT voyage_no, inland_ref, net_amount, cancelled_flag, remarks, line_count "
        "FROM qnm.inland_voyage WHERE net_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_voyage_period_2: %d rows', len(frame))
    return frame


def load_inland_voyage_open(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the inland voyage rows for one port of loading and tidy the column types."""
    query = (
        "SELECT voyage_no, inland_ref, net_amount, cancelled_flag, remarks, line_count "
        "FROM qnm.inland_voyage WHERE port_of_loading = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_voyage_open: %d rows', len(frame))
    return frame


def load_inland_voyage_delta(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the inland voyage rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT voyage_no, inland_ref, net_amount, cancelled_flag, remarks, line_count "
        "FROM qnm.inland_voyage WHERE cancelled_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_voyage_delta: %d rows', len(frame))
    return frame


def is_inland_voyage_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland voyage enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_voyage_delta_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the inland voyage rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT voyage_no, inland_ref, net_amount, cancelled_flag, remarks, line_count "
        "FROM qnm.inland_voyage WHERE surveyor_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_voyage_delta_2: %d rows', len(frame))
    return frame


