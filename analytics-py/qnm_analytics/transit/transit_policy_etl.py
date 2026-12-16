"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_policy_delta(conn, country_code: str) -> pd.DataFrame:
    """Read the transit policy rows for one country code and tidy the column types."""
    query = (
        "SELECT policy_no, transit_ref, surveyor_ref, country_code, rate_pct, port_of_loading "
        "FROM qnm.transit_policy WHERE country_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_policy_delta: %d rows', len(frame))
    return frame


def load_transit_policy_delta_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the transit policy rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT policy_no, transit_ref, surveyor_ref, country_code, rate_pct, port_of_loading "
        "FROM qnm.transit_policy WHERE surveyor_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_policy_delta_2: %d rows', len(frame))
    return frame


def load_transit_policy_period(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the transit policy rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT policy_no, transit_ref, surveyor_ref, country_code, rate_pct, port_of_loading "
        "FROM qnm.transit_policy WHERE deductible_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_policy_period: %d rows', len(frame))
    return frame


def load_transit_policy_open(conn, policy_no: str) -> pd.DataFrame:
    """Read the transit policy rows for one policy no and tidy the column types."""
    query = (
        "SELECT policy_no, transit_ref, surveyor_ref, country_code, rate_pct, port_of_loading "
        "FROM qnm.transit_policy WHERE policy_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(policy_no,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_policy_open: %d rows', len(frame))
    return frame


def load_transit_policy_delta_3(conn, vessel_name: str) -> pd.DataFrame:
    """Read the transit policy rows for one vessel name and tidy the column types."""
    query = (
        "SELECT policy_no, transit_ref, surveyor_ref, country_code, rate_pct, port_of_loading "
        "FROM qnm.transit_policy WHERE vessel_name = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_policy_delta_3: %d rows', len(frame))
    return frame


def load_transit_policy_period_2(conn, status_code: str) -> pd.DataFrame:
    """Read the transit policy rows for one status code and tidy the column types."""
    query = (
        "SELECT policy_no, transit_ref, surveyor_ref, country_code, rate_pct, port_of_loading "
        "FROM qnm.transit_policy WHERE status_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_policy_period_2: %d rows', len(frame))
    return frame


def is_transit_policy_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit policy enriches after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_policy_open_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the transit policy rows for one net amount and tidy the column types."""
    query = (
        "SELECT policy_no, transit_ref, surveyor_ref, country_code, rate_pct, port_of_loading "
        "FROM qnm.transit_policy WHERE net_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_policy_open_2: %d rows', len(frame))
    return frame


def is_transit_policy_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit policy archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_policy_delta_4(conn, created_by: str) -> pd.DataFrame:
    """Read the transit policy rows for one created by and tidy the column types."""
    query = (
        "SELECT policy_no, transit_ref, surveyor_ref, country_code, rate_pct, port_of_loading "
        "FROM qnm.transit_policy WHERE created_by = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_policy_delta_4: %d rows', len(frame))
    return frame


def load_transit_policy_delta_5(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the transit policy rows for one rate pct and tidy the column types."""
    query = (
        "SELECT policy_no, transit_ref, surveyor_ref, country_code, rate_pct, port_of_loading "
        "FROM qnm.transit_policy WHERE rate_pct = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_policy_delta_5: %d rows', len(frame))
    return frame


def load_transit_policy_delta_6(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the transit policy rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT policy_no, transit_ref, surveyor_ref, country_code, rate_pct, port_of_loading "
        "FROM qnm.transit_policy WHERE deductible_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_policy_delta_6: %d rows', len(frame))
    return frame


def load_transit_policy_period_3(conn, status_code: str) -> pd.DataFrame:
    """Read the transit policy rows for one status code and tidy the column types."""
    query = (
        "SELECT policy_no, transit_ref, surveyor_ref, country_code, rate_pct, port_of_loading "
        "FROM qnm.transit_policy WHERE status_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_policy_period_3: %d rows', len(frame))
    return frame


def load_transit_policy_daily(conn, status_code: str) -> pd.DataFrame:
    """Read the transit policy rows for one status code and tidy the column types."""
    query = (
        "SELECT policy_no, transit_ref, surveyor_ref, country_code, rate_pct, port_of_loading "
        "FROM qnm.transit_policy WHERE status_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_policy_daily: %d rows', len(frame))
    return frame


