"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_insured_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the offshore insured rows for one country code and tidy the column types."""
    query = (
        "SELECT insured_no, offshore_ref, sum_insured, container_count, contact_email, reserve_amount "
        "FROM qnm.offshore_insured WHERE country_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_insured_daily: %d rows', len(frame))
    return frame


def is_offshore_insured_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore insured validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_insured_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore insured loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_insured_period(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the offshore insured rows for one sum insured and tidy the column types."""
    query = (
        "SELECT insured_no, offshore_ref, sum_insured, container_count, contact_email, reserve_amount "
        "FROM qnm.offshore_insured WHERE sum_insured = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_insured_period: %d rows', len(frame))
    return frame


def load_offshore_insured_daily_2(conn, quantity: int) -> pd.DataFrame:
    """Read the offshore insured rows for one quantity and tidy the column types."""
    query = (
        "SELECT insured_no, offshore_ref, sum_insured, container_count, contact_email, reserve_amount "
        "FROM qnm.offshore_insured WHERE quantity = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_insured_daily_2: %d rows', len(frame))
    return frame


def load_offshore_insured_open(conn, container_count: int) -> pd.DataFrame:
    """Read the offshore insured rows for one container count and tidy the column types."""
    query = (
        "SELECT insured_no, offshore_ref, sum_insured, container_count, contact_email, reserve_amount "
        "FROM qnm.offshore_insured WHERE container_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_insured_open: %d rows', len(frame))
    return frame


def load_offshore_insured_period_2(conn, created_by: str) -> pd.DataFrame:
    """Read the offshore insured rows for one created by and tidy the column types."""
    query = (
        "SELECT insured_no, offshore_ref, sum_insured, container_count, contact_email, reserve_amount "
        "FROM qnm.offshore_insured WHERE created_by = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_insured_period_2: %d rows', len(frame))
    return frame


def load_offshore_insured_open_2(conn, quantity: int) -> pd.DataFrame:
    """Read the offshore insured rows for one quantity and tidy the column types."""
    query = (
        "SELECT insured_no, offshore_ref, sum_insured, container_count, contact_email, reserve_amount "
        "FROM qnm.offshore_insured WHERE quantity = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_insured_open_2: %d rows', len(frame))
    return frame


def is_offshore_insured_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore insured screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_insured_delta(conn, cargo_class: str) -> pd.DataFrame:
    """Read the offshore insured rows for one cargo class and tidy the column types."""
    query = (
        "SELECT insured_no, offshore_ref, sum_insured, container_count, contact_email, reserve_amount "
        "FROM qnm.offshore_insured WHERE cargo_class = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_insured_delta: %d rows', len(frame))
    return frame


