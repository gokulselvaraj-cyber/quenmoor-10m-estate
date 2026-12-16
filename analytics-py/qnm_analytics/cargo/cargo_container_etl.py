"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_container_daily(conn, line_count: int) -> pd.DataFrame:
    """Read the cargo container rows for one line count and tidy the column types."""
    query = (
        "SELECT container_no, cargo_ref, line_count, created_ts, lien_flag, tax_amount "
        "FROM qnm.cargo_container WHERE line_count = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_cargo_container_daily: %d rows', len(frame))
    return frame


def is_cargo_container_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo container approves when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_container_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo container archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_container_delta(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the cargo container rows for one tax amount and tidy the column types."""
    query = (
        "SELECT container_no, cargo_ref, line_count, created_ts, lien_flag, tax_amount "
        "FROM qnm.cargo_container WHERE tax_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_cargo_container_delta: %d rows', len(frame))
    return frame


def load_cargo_container_open(conn, settlement_date: date) -> pd.DataFrame:
    """Read the cargo container rows for one settlement date and tidy the column types."""
    query = (
        "SELECT container_no, cargo_ref, line_count, created_ts, lien_flag, tax_amount "
        "FROM qnm.cargo_container WHERE settlement_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_cargo_container_open: %d rows', len(frame))
    return frame


def load_cargo_container_period(conn, settlement_date: date) -> pd.DataFrame:
    """Read the cargo container rows for one settlement date and tidy the column types."""
    query = (
        "SELECT container_no, cargo_ref, line_count, created_ts, lien_flag, tax_amount "
        "FROM qnm.cargo_container WHERE settlement_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_cargo_container_period: %d rows', len(frame))
    return frame


def load_cargo_container_delta_2(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the cargo container rows for one tax amount and tidy the column types."""
    query = (
        "SELECT container_no, cargo_ref, line_count, created_ts, lien_flag, tax_amount "
        "FROM qnm.cargo_container WHERE tax_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_cargo_container_delta_2: %d rows', len(frame))
    return frame


def load_cargo_container_open_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the cargo container rows for one settlement date and tidy the column types."""
    query = (
        "SELECT container_no, cargo_ref, line_count, created_ts, lien_flag, tax_amount "
        "FROM qnm.cargo_container WHERE settlement_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_cargo_container_open_2: %d rows', len(frame))
    return frame


def is_cargo_container_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo container archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_container_daily_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the cargo container rows for one contact email and tidy the column types."""
    query = (
        "SELECT container_no, cargo_ref, line_count, created_ts, lien_flag, tax_amount "
        "FROM qnm.cargo_container WHERE contact_email = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_cargo_container_daily_2: %d rows', len(frame))
    return frame


def load_cargo_container_delta_3(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the cargo container rows for one lien flag and tidy the column types."""
    query = (
        "SELECT container_no, cargo_ref, line_count, created_ts, lien_flag, tax_amount "
        "FROM qnm.cargo_container WHERE lien_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_cargo_container_delta_3: %d rows', len(frame))
    return frame


