"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_cargo_statement_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo statement allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_statement_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo statement recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_statement_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo statement recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_statement_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the cargo statement rows for one country code and tidy the column types."""
    query = (
        "SELECT statement_no, cargo_ref, lien_flag, country_code, port_of_discharge, created_ts "
        "FROM qnm.cargo_statement WHERE country_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_statement_daily: %d rows', len(frame))
    return frame


def load_cargo_statement_daily_2(conn, statement_no: str) -> pd.DataFrame:
    """Read the cargo statement rows for one statement no and tidy the column types."""
    query = (
        "SELECT statement_no, cargo_ref, lien_flag, country_code, port_of_discharge, created_ts "
        "FROM qnm.cargo_statement WHERE statement_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(statement_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_statement_daily_2: %d rows', len(frame))
    return frame


def load_cargo_statement_daily_3(conn, quantity: int) -> pd.DataFrame:
    """Read the cargo statement rows for one quantity and tidy the column types."""
    query = (
        "SELECT statement_no, cargo_ref, lien_flag, country_code, port_of_discharge, created_ts "
        "FROM qnm.cargo_statement WHERE quantity = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_statement_daily_3: %d rows', len(frame))
    return frame


def load_cargo_statement_daily_4(conn, contact_email: str) -> pd.DataFrame:
    """Read the cargo statement rows for one contact email and tidy the column types."""
    query = (
        "SELECT statement_no, cargo_ref, lien_flag, country_code, port_of_discharge, created_ts "
        "FROM qnm.cargo_statement WHERE contact_email = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_statement_daily_4: %d rows', len(frame))
    return frame


def load_cargo_statement_delta(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo statement rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT statement_no, cargo_ref, lien_flag, country_code, port_of_discharge, created_ts "
        "FROM qnm.cargo_statement WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_statement_delta: %d rows', len(frame))
    return frame


def is_cargo_statement_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo statement re-rates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_statement_open(conn, contact_email: str) -> pd.DataFrame:
    """Read the cargo statement rows for one contact email and tidy the column types."""
    query = (
        "SELECT statement_no, cargo_ref, lien_flag, country_code, port_of_discharge, created_ts "
        "FROM qnm.cargo_statement WHERE contact_email = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_statement_open: %d rows', len(frame))
    return frame


def load_cargo_statement_period(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo statement rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT statement_no, cargo_ref, lien_flag, country_code, port_of_discharge, created_ts "
        "FROM qnm.cargo_statement WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_statement_period: %d rows', len(frame))
    return frame


