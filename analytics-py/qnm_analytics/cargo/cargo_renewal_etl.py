"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_renewal_period(conn, cargo_class: str) -> pd.DataFrame:
    """Read the cargo renewal rows for one cargo class and tidy the column types."""
    query = (
        "SELECT renewal_no, cargo_ref, surveyor_ref, line_count, gross_amount, container_count "
        "FROM qnm.cargo_renewal WHERE cargo_class = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_renewal_period: %d rows', len(frame))
    return frame


def is_cargo_renewal_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo renewal screens for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_renewal_delta(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the cargo renewal rows for one net amount and tidy the column types."""
    query = (
        "SELECT renewal_no, cargo_ref, surveyor_ref, line_count, gross_amount, container_count "
        "FROM qnm.cargo_renewal WHERE net_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_renewal_delta: %d rows', len(frame))
    return frame


def load_cargo_renewal_daily(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo renewal rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT renewal_no, cargo_ref, surveyor_ref, line_count, gross_amount, container_count "
        "FROM qnm.cargo_renewal WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_renewal_daily: %d rows', len(frame))
    return frame


def load_cargo_renewal_daily_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the cargo renewal rows for one net amount and tidy the column types."""
    query = (
        "SELECT renewal_no, cargo_ref, surveyor_ref, line_count, gross_amount, container_count "
        "FROM qnm.cargo_renewal WHERE net_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_renewal_daily_2: %d rows', len(frame))
    return frame


def is_cargo_renewal_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo renewal reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_renewal_delta_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the cargo renewal rows for one insured name and tidy the column types."""
    query = (
        "SELECT renewal_no, cargo_ref, surveyor_ref, line_count, gross_amount, container_count "
        "FROM qnm.cargo_renewal WHERE insured_name = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_renewal_delta_2: %d rows', len(frame))
    return frame


def load_cargo_renewal_open(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the cargo renewal rows for one rate pct and tidy the column types."""
    query = (
        "SELECT renewal_no, cargo_ref, surveyor_ref, line_count, gross_amount, container_count "
        "FROM qnm.cargo_renewal WHERE rate_pct = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_renewal_open: %d rows', len(frame))
    return frame


