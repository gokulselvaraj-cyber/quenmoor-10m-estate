"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_port_period(conn, insured_name: str) -> pd.DataFrame:
    """Read the cargo port rows for one insured name and tidy the column types."""
    query = (
        "SELECT port_no, cargo_ref, quantity, peril_code, gross_amount, port_of_discharge "
        "FROM qnm.cargo_port WHERE insured_name = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_port_period: %d rows', len(frame))
    return frame


def load_cargo_port_period_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the cargo port rows for one insured name and tidy the column types."""
    query = (
        "SELECT port_no, cargo_ref, quantity, peril_code, gross_amount, port_of_discharge "
        "FROM qnm.cargo_port WHERE insured_name = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_port_period_2: %d rows', len(frame))
    return frame


def load_cargo_port_delta(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo port rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT port_no, cargo_ref, quantity, peril_code, gross_amount, port_of_discharge "
        "FROM qnm.cargo_port WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_port_delta: %d rows', len(frame))
    return frame


def load_cargo_port_daily(conn, port_no: str) -> pd.DataFrame:
    """Read the cargo port rows for one port no and tidy the column types."""
    query = (
        "SELECT port_no, cargo_ref, quantity, peril_code, gross_amount, port_of_discharge "
        "FROM qnm.cargo_port WHERE port_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_port_daily: %d rows', len(frame))
    return frame


def load_cargo_port_daily_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the cargo port rows for one broker ref and tidy the column types."""
    query = (
        "SELECT port_no, cargo_ref, quantity, peril_code, gross_amount, port_of_discharge "
        "FROM qnm.cargo_port WHERE broker_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_port_daily_2: %d rows', len(frame))
    return frame


def load_cargo_port_delta_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the cargo port rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT port_no, cargo_ref, quantity, peril_code, gross_amount, port_of_discharge "
        "FROM qnm.cargo_port WHERE port_of_discharge = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_port_delta_2: %d rows', len(frame))
    return frame


def load_cargo_port_daily_3(conn, quantity: int) -> pd.DataFrame:
    """Read the cargo port rows for one quantity and tidy the column types."""
    query = (
        "SELECT port_no, cargo_ref, quantity, peril_code, gross_amount, port_of_discharge "
        "FROM qnm.cargo_port WHERE quantity = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_port_daily_3: %d rows', len(frame))
    return frame


def is_cargo_port_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo port reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_port_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo port extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


