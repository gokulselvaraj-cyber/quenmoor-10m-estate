"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_allocation_open(conn, insured_name: str) -> pd.DataFrame:
    """Read the transit allocation rows for one insured name and tidy the column types."""
    query = (
        "SELECT allocation_no, transit_ref, insured_name, treaty_ref, rate_pct, port_of_loading "
        "FROM qnm.transit_allocation WHERE insured_name = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_allocation_open: %d rows', len(frame))
    return frame


def load_transit_allocation_open_2(conn, country_code: str) -> pd.DataFrame:
    """Read the transit allocation rows for one country code and tidy the column types."""
    query = (
        "SELECT allocation_no, transit_ref, insured_name, treaty_ref, rate_pct, port_of_loading "
        "FROM qnm.transit_allocation WHERE country_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_allocation_open_2: %d rows', len(frame))
    return frame


def load_transit_allocation_open_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the transit allocation rows for one insured name and tidy the column types."""
    query = (
        "SELECT allocation_no, transit_ref, insured_name, treaty_ref, rate_pct, port_of_loading "
        "FROM qnm.transit_allocation WHERE insured_name = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_allocation_open_3: %d rows', len(frame))
    return frame


def load_transit_allocation_delta(conn, allocation_no: str) -> pd.DataFrame:
    """Read the transit allocation rows for one allocation no and tidy the column types."""
    query = (
        "SELECT allocation_no, transit_ref, insured_name, treaty_ref, rate_pct, port_of_loading "
        "FROM qnm.transit_allocation WHERE allocation_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(allocation_no,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_allocation_delta: %d rows', len(frame))
    return frame


def load_transit_allocation_open_4(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit allocation rows for one transit ref and tidy the column types."""
    query = (
        "SELECT allocation_no, transit_ref, insured_name, treaty_ref, rate_pct, port_of_loading "
        "FROM qnm.transit_allocation WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_allocation_open_4: %d rows', len(frame))
    return frame


def is_transit_allocation_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit allocation validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_allocation_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the transit allocation rows for one country code and tidy the column types."""
    query = (
        "SELECT allocation_no, transit_ref, insured_name, treaty_ref, rate_pct, port_of_loading "
        "FROM qnm.transit_allocation WHERE country_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_allocation_daily: %d rows', len(frame))
    return frame


def load_transit_allocation_daily_2(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit allocation rows for one transit ref and tidy the column types."""
    query = (
        "SELECT allocation_no, transit_ref, insured_name, treaty_ref, rate_pct, port_of_loading "
        "FROM qnm.transit_allocation WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_allocation_daily_2: %d rows', len(frame))
    return frame


def load_transit_allocation_delta_2(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit allocation rows for one transit ref and tidy the column types."""
    query = (
        "SELECT allocation_no, transit_ref, insured_name, treaty_ref, rate_pct, port_of_loading "
        "FROM qnm.transit_allocation WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_allocation_delta_2: %d rows', len(frame))
    return frame


def load_transit_allocation_period(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the transit allocation rows for one rate pct and tidy the column types."""
    query = (
        "SELECT allocation_no, transit_ref, insured_name, treaty_ref, rate_pct, port_of_loading "
        "FROM qnm.transit_allocation WHERE rate_pct = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_allocation_period: %d rows', len(frame))
    return frame


def load_transit_allocation_daily_3(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the transit allocation rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT allocation_no, transit_ref, insured_name, treaty_ref, rate_pct, port_of_loading "
        "FROM qnm.transit_allocation WHERE reserve_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_allocation_daily_3: %d rows', len(frame))
    return frame


def load_transit_allocation_period_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the transit allocation rows for one rate pct and tidy the column types."""
    query = (
        "SELECT allocation_no, transit_ref, insured_name, treaty_ref, rate_pct, port_of_loading "
        "FROM qnm.transit_allocation WHERE rate_pct = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_allocation_period_2: %d rows', len(frame))
    return frame


