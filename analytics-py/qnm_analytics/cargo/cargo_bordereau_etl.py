"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_bordereau_open(conn, insured_name: str) -> pd.DataFrame:
    """Read the cargo bordereau rows for one insured name and tidy the column types."""
    query = (
        "SELECT bordereau_no, cargo_ref, deductible_amount, status_code, created_by, cancelled_flag "
        "FROM qnm.cargo_bordereau WHERE insured_name = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_cargo_bordereau_open: %d rows', len(frame))
    return frame


def is_cargo_bordereau_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo bordereau validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_bordereau_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo bordereau screens for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_bordereau_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo bordereau reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_bordereau_period(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the cargo bordereau rows for one updated ts and tidy the column types."""
    query = (
        "SELECT bordereau_no, cargo_ref, deductible_amount, status_code, created_by, cancelled_flag "
        "FROM qnm.cargo_bordereau WHERE updated_ts = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_cargo_bordereau_period: %d rows', len(frame))
    return frame


def load_cargo_bordereau_open_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the cargo bordereau rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT bordereau_no, cargo_ref, deductible_amount, status_code, created_by, cancelled_flag "
        "FROM qnm.cargo_bordereau WHERE gross_weight_kg = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_cargo_bordereau_open_2: %d rows', len(frame))
    return frame


def load_cargo_bordereau_period_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the cargo bordereau rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT bordereau_no, cargo_ref, deductible_amount, status_code, created_by, cancelled_flag "
        "FROM qnm.cargo_bordereau WHERE cancelled_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_cargo_bordereau_period_2: %d rows', len(frame))
    return frame


def load_cargo_bordereau_daily(conn, status_code: str) -> pd.DataFrame:
    """Read the cargo bordereau rows for one status code and tidy the column types."""
    query = (
        "SELECT bordereau_no, cargo_ref, deductible_amount, status_code, created_by, cancelled_flag "
        "FROM qnm.cargo_bordereau WHERE status_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_cargo_bordereau_daily: %d rows', len(frame))
    return frame


