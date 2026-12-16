"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_invoice_open(conn, vessel_name: str) -> pd.DataFrame:
    """Read the transit invoice rows for one vessel name and tidy the column types."""
    query = (
        "SELECT invoice_no, transit_ref, quantity, created_ts, lien_flag, rate_pct "
        "FROM qnm.transit_invoice WHERE vessel_name = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_invoice_open: %d rows', len(frame))
    return frame


def load_transit_invoice_delta(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the transit invoice rows for one created ts and tidy the column types."""
    query = (
        "SELECT invoice_no, transit_ref, quantity, created_ts, lien_flag, rate_pct "
        "FROM qnm.transit_invoice WHERE created_ts = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_invoice_delta: %d rows', len(frame))
    return frame


def is_transit_invoice_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit invoice posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_invoice_period(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the transit invoice rows for one port of loading and tidy the column types."""
    query = (
        "SELECT invoice_no, transit_ref, quantity, created_ts, lien_flag, rate_pct "
        "FROM qnm.transit_invoice WHERE port_of_loading = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_invoice_period: %d rows', len(frame))
    return frame


def is_transit_invoice_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit invoice extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_invoice_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit invoice loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_invoice_open_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the transit invoice rows for one port of loading and tidy the column types."""
    query = (
        "SELECT invoice_no, transit_ref, quantity, created_ts, lien_flag, rate_pct "
        "FROM qnm.transit_invoice WHERE port_of_loading = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_invoice_open_2: %d rows', len(frame))
    return frame


def load_transit_invoice_delta_2(conn, quantity: int) -> pd.DataFrame:
    """Read the transit invoice rows for one quantity and tidy the column types."""
    query = (
        "SELECT invoice_no, transit_ref, quantity, created_ts, lien_flag, rate_pct "
        "FROM qnm.transit_invoice WHERE quantity = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_invoice_delta_2: %d rows', len(frame))
    return frame


def load_transit_invoice_daily(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the transit invoice rows for one sum insured and tidy the column types."""
    query = (
        "SELECT invoice_no, transit_ref, quantity, created_ts, lien_flag, rate_pct "
        "FROM qnm.transit_invoice WHERE sum_insured = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_invoice_daily: %d rows', len(frame))
    return frame


def is_transit_invoice_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit invoice re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_invoice_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit invoice allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_invoice_period_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the transit invoice rows for one lien flag and tidy the column types."""
    query = (
        "SELECT invoice_no, transit_ref, quantity, created_ts, lien_flag, rate_pct "
        "FROM qnm.transit_invoice WHERE lien_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_transit_invoice_period_2: %d rows', len(frame))
    return frame


