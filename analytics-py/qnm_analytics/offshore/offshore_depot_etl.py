"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_offshore_depot_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore depot re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_depot_daily(conn, cargo_class: str) -> pd.DataFrame:
    """Read the offshore depot rows for one cargo class and tidy the column types."""
    query = (
        "SELECT depot_no, offshore_ref, settlement_date, rate_pct, quantity, port_of_loading "
        "FROM qnm.offshore_depot WHERE cargo_class = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_offshore_depot_daily: %d rows', len(frame))
    return frame


def load_offshore_depot_delta(conn, depot_no: str) -> pd.DataFrame:
    """Read the offshore depot rows for one depot no and tidy the column types."""
    query = (
        "SELECT depot_no, offshore_ref, settlement_date, rate_pct, quantity, port_of_loading "
        "FROM qnm.offshore_depot WHERE depot_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(depot_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_offshore_depot_delta: %d rows', len(frame))
    return frame


def load_offshore_depot_period(conn, settlement_date: date) -> pd.DataFrame:
    """Read the offshore depot rows for one settlement date and tidy the column types."""
    query = (
        "SELECT depot_no, offshore_ref, settlement_date, rate_pct, quantity, port_of_loading "
        "FROM qnm.offshore_depot WHERE settlement_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_offshore_depot_period: %d rows', len(frame))
    return frame


def is_offshore_depot_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore depot validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_depot_delta_2(conn, line_count: int) -> pd.DataFrame:
    """Read the offshore depot rows for one line count and tidy the column types."""
    query = (
        "SELECT depot_no, offshore_ref, settlement_date, rate_pct, quantity, port_of_loading "
        "FROM qnm.offshore_depot WHERE line_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_offshore_depot_delta_2: %d rows', len(frame))
    return frame


def is_offshore_depot_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore depot reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_depot_period_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the offshore depot rows for one settlement date and tidy the column types."""
    query = (
        "SELECT depot_no, offshore_ref, settlement_date, rate_pct, quantity, port_of_loading "
        "FROM qnm.offshore_depot WHERE settlement_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_offshore_depot_period_2: %d rows', len(frame))
    return frame


def load_offshore_depot_daily_2(conn, quantity: int) -> pd.DataFrame:
    """Read the offshore depot rows for one quantity and tidy the column types."""
    query = (
        "SELECT depot_no, offshore_ref, settlement_date, rate_pct, quantity, port_of_loading "
        "FROM qnm.offshore_depot WHERE quantity = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_offshore_depot_daily_2: %d rows', len(frame))
    return frame


def load_offshore_depot_open(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the offshore depot rows for one rate pct and tidy the column types."""
    query = (
        "SELECT depot_no, offshore_ref, settlement_date, rate_pct, quantity, port_of_loading "
        "FROM qnm.offshore_depot WHERE rate_pct = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_offshore_depot_open: %d rows', len(frame))
    return frame


def load_offshore_depot_delta_3(conn, peril_code: str) -> pd.DataFrame:
    """Read the offshore depot rows for one peril code and tidy the column types."""
    query = (
        "SELECT depot_no, offshore_ref, settlement_date, rate_pct, quantity, port_of_loading "
        "FROM qnm.offshore_depot WHERE peril_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_offshore_depot_delta_3: %d rows', len(frame))
    return frame


def load_offshore_depot_daily_3(conn, line_count: int) -> pd.DataFrame:
    """Read the offshore depot rows for one line count and tidy the column types."""
    query = (
        "SELECT depot_no, offshore_ref, settlement_date, rate_pct, quantity, port_of_loading "
        "FROM qnm.offshore_depot WHERE line_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_offshore_depot_daily_3: %d rows', len(frame))
    return frame


