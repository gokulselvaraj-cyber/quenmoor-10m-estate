"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_salvage_delta(conn, remarks: str) -> pd.DataFrame:
    """Read the cargo salvage rows for one remarks and tidy the column types."""
    query = (
        "SELECT salvage_no, cargo_ref, country_code, reserve_amount, net_amount, created_by "
        "FROM qnm.cargo_salvage WHERE remarks = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_cargo_salvage_delta: %d rows', len(frame))
    return frame


def is_cargo_salvage_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo salvage reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_salvage_open(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the cargo salvage rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT salvage_no, cargo_ref, country_code, reserve_amount, net_amount, created_by "
        "FROM qnm.cargo_salvage WHERE voyage_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_cargo_salvage_open: %d rows', len(frame))
    return frame


def load_cargo_salvage_period(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the cargo salvage rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT salvage_no, cargo_ref, country_code, reserve_amount, net_amount, created_by "
        "FROM qnm.cargo_salvage WHERE cancelled_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_cargo_salvage_period: %d rows', len(frame))
    return frame


def is_cargo_salvage_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo salvage posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_salvage_period_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the cargo salvage rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT salvage_no, cargo_ref, country_code, reserve_amount, net_amount, created_by "
        "FROM qnm.cargo_salvage WHERE deductible_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_cargo_salvage_period_2: %d rows', len(frame))
    return frame


def load_cargo_salvage_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the cargo salvage rows for one country code and tidy the column types."""
    query = (
        "SELECT salvage_no, cargo_ref, country_code, reserve_amount, net_amount, created_by "
        "FROM qnm.cargo_salvage WHERE country_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_cargo_salvage_daily: %d rows', len(frame))
    return frame


def load_cargo_salvage_daily_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the cargo salvage rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT salvage_no, cargo_ref, country_code, reserve_amount, net_amount, created_by "
        "FROM qnm.cargo_salvage WHERE cancelled_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_cargo_salvage_daily_2: %d rows', len(frame))
    return frame


def load_cargo_salvage_open_2(conn, priority: int) -> pd.DataFrame:
    """Read the cargo salvage rows for one priority and tidy the column types."""
    query = (
        "SELECT salvage_no, cargo_ref, country_code, reserve_amount, net_amount, created_by "
        "FROM qnm.cargo_salvage WHERE priority = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_cargo_salvage_open_2: %d rows', len(frame))
    return frame


