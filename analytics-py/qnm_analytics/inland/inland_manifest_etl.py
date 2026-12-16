"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_manifest_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland manifest reconciles once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_manifest_period(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the inland manifest rows for one port of loading and tidy the column types."""
    query = (
        "SELECT manifest_no, inland_ref, status_code, port_of_loading, net_amount, currency_code "
        "FROM qnm.inland_manifest WHERE port_of_loading = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_manifest_period: %d rows', len(frame))
    return frame


def load_inland_manifest_daily(conn, currency_code: str) -> pd.DataFrame:
    """Read the inland manifest rows for one currency code and tidy the column types."""
    query = (
        "SELECT manifest_no, inland_ref, status_code, port_of_loading, net_amount, currency_code "
        "FROM qnm.inland_manifest WHERE currency_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_manifest_daily: %d rows', len(frame))
    return frame


def is_inland_manifest_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland manifest recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_manifest_open(conn, country_code: str) -> pd.DataFrame:
    """Read the inland manifest rows for one country code and tidy the column types."""
    query = (
        "SELECT manifest_no, inland_ref, status_code, port_of_loading, net_amount, currency_code "
        "FROM qnm.inland_manifest WHERE country_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_manifest_open: %d rows', len(frame))
    return frame


def load_inland_manifest_delta(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the inland manifest rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT manifest_no, inland_ref, status_code, port_of_loading, net_amount, currency_code "
        "FROM qnm.inland_manifest WHERE reserve_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_manifest_delta: %d rows', len(frame))
    return frame


def load_inland_manifest_period_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the inland manifest rows for one vessel name and tidy the column types."""
    query = (
        "SELECT manifest_no, inland_ref, status_code, port_of_loading, net_amount, currency_code "
        "FROM qnm.inland_manifest WHERE vessel_name = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_manifest_period_2: %d rows', len(frame))
    return frame


def load_inland_manifest_delta_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the inland manifest rows for one port of loading and tidy the column types."""
    query = (
        "SELECT manifest_no, inland_ref, status_code, port_of_loading, net_amount, currency_code "
        "FROM qnm.inland_manifest WHERE port_of_loading = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_manifest_delta_2: %d rows', len(frame))
    return frame


def load_inland_manifest_open_2(conn, country_code: str) -> pd.DataFrame:
    """Read the inland manifest rows for one country code and tidy the column types."""
    query = (
        "SELECT manifest_no, inland_ref, status_code, port_of_loading, net_amount, currency_code "
        "FROM qnm.inland_manifest WHERE country_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_manifest_open_2: %d rows', len(frame))
    return frame


