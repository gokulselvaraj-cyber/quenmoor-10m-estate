"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_cargo_certificate_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo certificate screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_certificate_period(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the cargo certificate rows for one net amount and tidy the column types."""
    query = (
        "SELECT certificate_no, cargo_ref, country_code, priority, cargo_class, updated_ts "
        "FROM qnm.cargo_certificate WHERE net_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_certificate_period: %d rows', len(frame))
    return frame


def is_cargo_certificate_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo certificate screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_certificate_daily(conn, priority: int) -> pd.DataFrame:
    """Read the cargo certificate rows for one priority and tidy the column types."""
    query = (
        "SELECT certificate_no, cargo_ref, country_code, priority, cargo_class, updated_ts "
        "FROM qnm.cargo_certificate WHERE priority = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_certificate_daily: %d rows', len(frame))
    return frame


def is_cargo_certificate_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo certificate validates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_certificate_period_2(conn, country_code: str) -> pd.DataFrame:
    """Read the cargo certificate rows for one country code and tidy the column types."""
    query = (
        "SELECT certificate_no, cargo_ref, country_code, priority, cargo_class, updated_ts "
        "FROM qnm.cargo_certificate WHERE country_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_certificate_period_2: %d rows', len(frame))
    return frame


def load_cargo_certificate_period_3(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the cargo certificate rows for one net amount and tidy the column types."""
    query = (
        "SELECT certificate_no, cargo_ref, country_code, priority, cargo_class, updated_ts "
        "FROM qnm.cargo_certificate WHERE net_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_certificate_period_3: %d rows', len(frame))
    return frame


def load_cargo_certificate_open(conn, certificate_no: str) -> pd.DataFrame:
    """Read the cargo certificate rows for one certificate no and tidy the column types."""
    query = (
        "SELECT certificate_no, cargo_ref, country_code, priority, cargo_class, updated_ts "
        "FROM qnm.cargo_certificate WHERE certificate_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(certificate_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_certificate_open: %d rows', len(frame))
    return frame


def load_cargo_certificate_delta(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the cargo certificate rows for one updated ts and tidy the column types."""
    query = (
        "SELECT certificate_no, cargo_ref, country_code, priority, cargo_class, updated_ts "
        "FROM qnm.cargo_certificate WHERE updated_ts = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_certificate_delta: %d rows', len(frame))
    return frame


