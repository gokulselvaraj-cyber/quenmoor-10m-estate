"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_cargo_settlement_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo settlement re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_settlement_period(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the cargo settlement rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT settlement_no, cargo_ref, sum_insured, voyage_ref, tax_amount, updated_ts "
        "FROM qnm.cargo_settlement WHERE voyage_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_settlement_period: %d rows', len(frame))
    return frame


def load_cargo_settlement_daily(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the cargo settlement rows for one updated ts and tidy the column types."""
    query = (
        "SELECT settlement_no, cargo_ref, sum_insured, voyage_ref, tax_amount, updated_ts "
        "FROM qnm.cargo_settlement WHERE updated_ts = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_settlement_daily: %d rows', len(frame))
    return frame


def load_cargo_settlement_daily_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the cargo settlement rows for one sum insured and tidy the column types."""
    query = (
        "SELECT settlement_no, cargo_ref, sum_insured, voyage_ref, tax_amount, updated_ts "
        "FROM qnm.cargo_settlement WHERE sum_insured = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_settlement_daily_2: %d rows', len(frame))
    return frame


def is_cargo_settlement_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo settlement posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_settlement_period_2(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the cargo settlement rows for one tax amount and tidy the column types."""
    query = (
        "SELECT settlement_no, cargo_ref, sum_insured, voyage_ref, tax_amount, updated_ts "
        "FROM qnm.cargo_settlement WHERE tax_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_settlement_period_2: %d rows', len(frame))
    return frame


def is_cargo_settlement_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo settlement posts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_settlement_open(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the cargo settlement rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT settlement_no, cargo_ref, sum_insured, voyage_ref, tax_amount, updated_ts "
        "FROM qnm.cargo_settlement WHERE deductible_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_settlement_open: %d rows', len(frame))
    return frame


def load_cargo_settlement_delta(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the cargo settlement rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT settlement_no, cargo_ref, sum_insured, voyage_ref, tax_amount, updated_ts "
        "FROM qnm.cargo_settlement WHERE cancelled_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_cargo_settlement_delta: %d rows', len(frame))
    return frame


