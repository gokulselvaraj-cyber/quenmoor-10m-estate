"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_currency_daily(conn, broker_ref: str) -> pd.DataFrame:
    """Read the offshore currency rows for one broker ref and tidy the column types."""
    query = (
        "SELECT currency_no, offshore_ref, country_code, line_count, broker_ref, voyage_ref "
        "FROM qnm.offshore_currency WHERE broker_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_offshore_currency_daily: %d rows', len(frame))
    return frame


def is_offshore_currency_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore currency enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_currency_daily_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the offshore currency rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT currency_no, offshore_ref, country_code, line_count, broker_ref, voyage_ref "
        "FROM qnm.offshore_currency WHERE voyage_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_offshore_currency_daily_2: %d rows', len(frame))
    return frame


def load_offshore_currency_open(conn, country_code: str) -> pd.DataFrame:
    """Read the offshore currency rows for one country code and tidy the column types."""
    query = (
        "SELECT currency_no, offshore_ref, country_code, line_count, broker_ref, voyage_ref "
        "FROM qnm.offshore_currency WHERE country_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    log.info('load_offshore_currency_open: %d rows', len(frame))
    return frame


def load_offshore_currency_open_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the offshore currency rows for one approved flag and tidy the column types."""
    query = (
        "SELECT currency_no, offshore_ref, country_code, line_count, broker_ref, voyage_ref "
        "FROM qnm.offshore_currency WHERE approved_flag = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    log.info('load_offshore_currency_open_2: %d rows', len(frame))
    return frame


def load_offshore_currency_period(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the offshore currency rows for one port of loading and tidy the column types."""
    query = (
        "SELECT currency_no, offshore_ref, country_code, line_count, broker_ref, voyage_ref "
        "FROM qnm.offshore_currency WHERE port_of_loading = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_offshore_currency_period: %d rows', len(frame))
    return frame


