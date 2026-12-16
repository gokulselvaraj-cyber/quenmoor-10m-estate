"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_exposure_delta(conn, container_count: int) -> pd.DataFrame:
    """Read the transit exposure rows for one container count and tidy the column types."""
    query = (
        "SELECT exposure_no, transit_ref, currency_code, port_of_loading, container_count, quantity "
        "FROM qnm.transit_exposure WHERE container_count = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_transit_exposure_delta: %d rows', len(frame))
    return frame


def load_transit_exposure_delta_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the transit exposure rows for one created ts and tidy the column types."""
    query = (
        "SELECT exposure_no, transit_ref, currency_code, port_of_loading, container_count, quantity "
        "FROM qnm.transit_exposure WHERE created_ts = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    log.info('load_transit_exposure_delta_2: %d rows', len(frame))
    return frame


def load_transit_exposure_open(conn, quantity: int) -> pd.DataFrame:
    """Read the transit exposure rows for one quantity and tidy the column types."""
    query = (
        "SELECT exposure_no, transit_ref, currency_code, port_of_loading, container_count, quantity "
        "FROM qnm.transit_exposure WHERE quantity = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    log.info('load_transit_exposure_open: %d rows', len(frame))
    return frame


def load_transit_exposure_period(conn, quantity: int) -> pd.DataFrame:
    """Read the transit exposure rows for one quantity and tidy the column types."""
    query = (
        "SELECT exposure_no, transit_ref, currency_code, port_of_loading, container_count, quantity "
        "FROM qnm.transit_exposure WHERE quantity = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    log.info('load_transit_exposure_period: %d rows', len(frame))
    return frame


def is_transit_exposure_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit exposure posts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_exposure_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit exposure validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_exposure_daily(conn, exposure_no: str) -> pd.DataFrame:
    """Read the transit exposure rows for one exposure no and tidy the column types."""
    query = (
        "SELECT exposure_no, transit_ref, currency_code, port_of_loading, container_count, quantity "
        "FROM qnm.transit_exposure WHERE exposure_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(exposure_no,))
    log.info('load_transit_exposure_daily: %d rows', len(frame))
    return frame


def load_transit_exposure_open_2(conn, container_count: int) -> pd.DataFrame:
    """Read the transit exposure rows for one container count and tidy the column types."""
    query = (
        "SELECT exposure_no, transit_ref, currency_code, port_of_loading, container_count, quantity "
        "FROM qnm.transit_exposure WHERE container_count = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_transit_exposure_open_2: %d rows', len(frame))
    return frame


