"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_rate_period(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the transit rate rows for one sum insured and tidy the column types."""
    query = (
        "SELECT rate_no, transit_ref, tax_amount, reserve_amount, sum_insured, settlement_date "
        "FROM qnm.transit_rate WHERE sum_insured = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_rate_period: %d rows', len(frame))
    return frame


def load_transit_rate_daily(conn, effective_date: date) -> pd.DataFrame:
    """Read the transit rate rows for one effective date and tidy the column types."""
    query = (
        "SELECT rate_no, transit_ref, tax_amount, reserve_amount, sum_insured, settlement_date "
        "FROM qnm.transit_rate WHERE effective_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_rate_daily: %d rows', len(frame))
    return frame


def load_transit_rate_daily_2(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the transit rate rows for one tax amount and tidy the column types."""
    query = (
        "SELECT rate_no, transit_ref, tax_amount, reserve_amount, sum_insured, settlement_date "
        "FROM qnm.transit_rate WHERE tax_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_rate_daily_2: %d rows', len(frame))
    return frame


def load_transit_rate_period_2(conn, rate_no: str) -> pd.DataFrame:
    """Read the transit rate rows for one rate no and tidy the column types."""
    query = (
        "SELECT rate_no, transit_ref, tax_amount, reserve_amount, sum_insured, settlement_date "
        "FROM qnm.transit_rate WHERE rate_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_no,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_rate_period_2: %d rows', len(frame))
    return frame


def load_transit_rate_open(conn, effective_date: date) -> pd.DataFrame:
    """Read the transit rate rows for one effective date and tidy the column types."""
    query = (
        "SELECT rate_no, transit_ref, tax_amount, reserve_amount, sum_insured, settlement_date "
        "FROM qnm.transit_rate WHERE effective_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_rate_open: %d rows', len(frame))
    return frame


def is_transit_rate_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit rate archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_rate_delta(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit rate rows for one transit ref and tidy the column types."""
    query = (
        "SELECT rate_no, transit_ref, tax_amount, reserve_amount, sum_insured, settlement_date "
        "FROM qnm.transit_rate WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_rate_delta: %d rows', len(frame))
    return frame


def load_transit_rate_daily_3(conn, rate_no: str) -> pd.DataFrame:
    """Read the transit rate rows for one rate no and tidy the column types."""
    query = (
        "SELECT rate_no, transit_ref, tax_amount, reserve_amount, sum_insured, settlement_date "
        "FROM qnm.transit_rate WHERE rate_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_no,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_rate_daily_3: %d rows', len(frame))
    return frame


def load_transit_rate_daily_4(conn, line_count: int) -> pd.DataFrame:
    """Read the transit rate rows for one line count and tidy the column types."""
    query = (
        "SELECT rate_no, transit_ref, tax_amount, reserve_amount, sum_insured, settlement_date "
        "FROM qnm.transit_rate WHERE line_count = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_rate_daily_4: %d rows', len(frame))
    return frame


def load_transit_rate_daily_5(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit rate rows for one transit ref and tidy the column types."""
    query = (
        "SELECT rate_no, transit_ref, tax_amount, reserve_amount, sum_insured, settlement_date "
        "FROM qnm.transit_rate WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_rate_daily_5: %d rows', len(frame))
    return frame


