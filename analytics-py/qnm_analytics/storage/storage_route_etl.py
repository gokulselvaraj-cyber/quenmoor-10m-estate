"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_route_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage route validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_route_open(conn, cargo_class: str) -> pd.DataFrame:
    """Read the storage route rows for one cargo class and tidy the column types."""
    query = (
        "SELECT route_no, storage_ref, gross_amount, port_of_discharge, reserve_amount, broker_ref "
        "FROM qnm.storage_route WHERE cargo_class = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_route_open: %d rows', len(frame))
    return frame


def is_storage_route_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage route posts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_route_delta(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the storage route rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT route_no, storage_ref, gross_amount, port_of_discharge, reserve_amount, broker_ref "
        "FROM qnm.storage_route WHERE port_of_discharge = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_route_delta: %d rows', len(frame))
    return frame


def load_storage_route_open_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the storage route rows for one cargo class and tidy the column types."""
    query = (
        "SELECT route_no, storage_ref, gross_amount, port_of_discharge, reserve_amount, broker_ref "
        "FROM qnm.storage_route WHERE cargo_class = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_route_open_2: %d rows', len(frame))
    return frame


def load_storage_route_delta_2(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the storage route rows for one updated ts and tidy the column types."""
    query = (
        "SELECT route_no, storage_ref, gross_amount, port_of_discharge, reserve_amount, broker_ref "
        "FROM qnm.storage_route WHERE updated_ts = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_route_delta_2: %d rows', len(frame))
    return frame


def load_storage_route_delta_3(conn, settlement_date: date) -> pd.DataFrame:
    """Read the storage route rows for one settlement date and tidy the column types."""
    query = (
        "SELECT route_no, storage_ref, gross_amount, port_of_discharge, reserve_amount, broker_ref "
        "FROM qnm.storage_route WHERE settlement_date = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_route_delta_3: %d rows', len(frame))
    return frame


def load_storage_route_open_3(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the storage route rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT route_no, storage_ref, gross_amount, port_of_discharge, reserve_amount, broker_ref "
        "FROM qnm.storage_route WHERE reserve_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_route_open_3: %d rows', len(frame))
    return frame


