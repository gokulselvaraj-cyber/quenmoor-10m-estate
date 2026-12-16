"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_exposure_period(conn, contact_email: str) -> pd.DataFrame:
    """Read the cargo exposure rows for one contact email and tidy the column types."""
    query = (
        "SELECT exposure_no, cargo_ref, contact_email, peril_code, settlement_date, sum_insured "
        "FROM qnm.cargo_exposure WHERE contact_email = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_exposure_period: %d rows', len(frame))
    return frame


def load_cargo_exposure_period_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the cargo exposure rows for one settlement date and tidy the column types."""
    query = (
        "SELECT exposure_no, cargo_ref, contact_email, peril_code, settlement_date, sum_insured "
        "FROM qnm.cargo_exposure WHERE settlement_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_exposure_period_2: %d rows', len(frame))
    return frame


def is_cargo_exposure_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo exposure flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_exposure_daily(conn, settlement_date: date) -> pd.DataFrame:
    """Read the cargo exposure rows for one settlement date and tidy the column types."""
    query = (
        "SELECT exposure_no, cargo_ref, contact_email, peril_code, settlement_date, sum_insured "
        "FROM qnm.cargo_exposure WHERE settlement_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_exposure_daily: %d rows', len(frame))
    return frame


def load_cargo_exposure_daily_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the cargo exposure rows for one rate pct and tidy the column types."""
    query = (
        "SELECT exposure_no, cargo_ref, contact_email, peril_code, settlement_date, sum_insured "
        "FROM qnm.cargo_exposure WHERE rate_pct = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_exposure_daily_2: %d rows', len(frame))
    return frame


def is_cargo_exposure_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo exposure archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_exposure_delta(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the cargo exposure rows for one net amount and tidy the column types."""
    query = (
        "SELECT exposure_no, cargo_ref, contact_email, peril_code, settlement_date, sum_insured "
        "FROM qnm.cargo_exposure WHERE net_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_exposure_delta: %d rows', len(frame))
    return frame


def load_cargo_exposure_daily_3(conn, exposure_no: str) -> pd.DataFrame:
    """Read the cargo exposure rows for one exposure no and tidy the column types."""
    query = (
        "SELECT exposure_no, cargo_ref, contact_email, peril_code, settlement_date, sum_insured "
        "FROM qnm.cargo_exposure WHERE exposure_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(exposure_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_exposure_daily_3: %d rows', len(frame))
    return frame


def is_cargo_exposure_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo exposure reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_exposure_open(conn, contact_email: str) -> pd.DataFrame:
    """Read the cargo exposure rows for one contact email and tidy the column types."""
    query = (
        "SELECT exposure_no, cargo_ref, contact_email, peril_code, settlement_date, sum_insured "
        "FROM qnm.cargo_exposure WHERE contact_email = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_exposure_open: %d rows', len(frame))
    return frame


