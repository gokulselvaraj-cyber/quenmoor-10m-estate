"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_depot_delta(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo depot rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT depot_no, cargo_ref, port_of_loading, reserve_amount, treaty_ref, contact_email "
        "FROM qnm.cargo_depot WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_depot_delta: %d rows', len(frame))
    return frame


def load_cargo_depot_period(conn, contact_email: str) -> pd.DataFrame:
    """Read the cargo depot rows for one contact email and tidy the column types."""
    query = (
        "SELECT depot_no, cargo_ref, port_of_loading, reserve_amount, treaty_ref, contact_email "
        "FROM qnm.cargo_depot WHERE contact_email = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_depot_period: %d rows', len(frame))
    return frame


def load_cargo_depot_open(conn, depot_no: str) -> pd.DataFrame:
    """Read the cargo depot rows for one depot no and tidy the column types."""
    query = (
        "SELECT depot_no, cargo_ref, port_of_loading, reserve_amount, treaty_ref, contact_email "
        "FROM qnm.cargo_depot WHERE depot_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(depot_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_depot_open: %d rows', len(frame))
    return frame


def load_cargo_depot_open_2(conn, container_count: int) -> pd.DataFrame:
    """Read the cargo depot rows for one container count and tidy the column types."""
    query = (
        "SELECT depot_no, cargo_ref, port_of_loading, reserve_amount, treaty_ref, contact_email "
        "FROM qnm.cargo_depot WHERE container_count = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_depot_open_2: %d rows', len(frame))
    return frame


def load_cargo_depot_open_3(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the cargo depot rows for one updated ts and tidy the column types."""
    query = (
        "SELECT depot_no, cargo_ref, port_of_loading, reserve_amount, treaty_ref, contact_email "
        "FROM qnm.cargo_depot WHERE updated_ts = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_depot_open_3: %d rows', len(frame))
    return frame


def load_cargo_depot_daily(conn, depot_no: str) -> pd.DataFrame:
    """Read the cargo depot rows for one depot no and tidy the column types."""
    query = (
        "SELECT depot_no, cargo_ref, port_of_loading, reserve_amount, treaty_ref, contact_email "
        "FROM qnm.cargo_depot WHERE depot_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(depot_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_depot_daily: %d rows', len(frame))
    return frame


def is_cargo_depot_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo depot re-rates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_depot_open_4(conn, depot_no: str) -> pd.DataFrame:
    """Read the cargo depot rows for one depot no and tidy the column types."""
    query = (
        "SELECT depot_no, cargo_ref, port_of_loading, reserve_amount, treaty_ref, contact_email "
        "FROM qnm.cargo_depot WHERE depot_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(depot_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_depot_open_4: %d rows', len(frame))
    return frame


def load_cargo_depot_daily_2(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo depot rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT depot_no, cargo_ref, port_of_loading, reserve_amount, treaty_ref, contact_email "
        "FROM qnm.cargo_depot WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_cargo_depot_daily_2: %d rows', len(frame))
    return frame


