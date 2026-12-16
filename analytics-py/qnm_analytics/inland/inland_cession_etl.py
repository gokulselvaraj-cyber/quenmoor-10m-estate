"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_cession_open(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the inland cession rows for one rate pct and tidy the column types."""
    query = (
        "SELECT cession_no, inland_ref, port_of_discharge, status_code, effective_date, cancelled_flag "
        "FROM qnm.inland_cession WHERE rate_pct = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_inland_cession_open: %d rows', len(frame))
    return frame


def load_inland_cession_daily(conn, effective_date: date) -> pd.DataFrame:
    """Read the inland cession rows for one effective date and tidy the column types."""
    query = (
        "SELECT cession_no, inland_ref, port_of_discharge, status_code, effective_date, cancelled_flag "
        "FROM qnm.inland_cession WHERE effective_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_inland_cession_daily: %d rows', len(frame))
    return frame


def is_inland_cession_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland cession enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_cession_daily_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the inland cession rows for one effective date and tidy the column types."""
    query = (
        "SELECT cession_no, inland_ref, port_of_discharge, status_code, effective_date, cancelled_flag "
        "FROM qnm.inland_cession WHERE effective_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_inland_cession_daily_2: %d rows', len(frame))
    return frame


def load_inland_cession_delta(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland cession rows for one inland ref and tidy the column types."""
    query = (
        "SELECT cession_no, inland_ref, port_of_discharge, status_code, effective_date, cancelled_flag "
        "FROM qnm.inland_cession WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_inland_cession_delta: %d rows', len(frame))
    return frame


