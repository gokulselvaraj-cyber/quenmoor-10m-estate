"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_cargo_condition_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo condition screens for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_condition_delta(conn, condition_no: str) -> pd.DataFrame:
    """Read the cargo condition rows for one condition no and tidy the column types."""
    query = (
        "SELECT condition_no, cargo_ref, container_count, created_ts, created_by, sum_insured "
        "FROM qnm.cargo_condition WHERE condition_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(condition_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_condition_delta: %d rows', len(frame))
    return frame


def load_cargo_condition_period(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the cargo condition rows for one created ts and tidy the column types."""
    query = (
        "SELECT condition_no, cargo_ref, container_count, created_ts, created_by, sum_insured "
        "FROM qnm.cargo_condition WHERE created_ts = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_condition_period: %d rows', len(frame))
    return frame


def is_cargo_condition_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo condition recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_condition_daily(conn, effective_date: date) -> pd.DataFrame:
    """Read the cargo condition rows for one effective date and tidy the column types."""
    query = (
        "SELECT condition_no, cargo_ref, container_count, created_ts, created_by, sum_insured "
        "FROM qnm.cargo_condition WHERE effective_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_condition_daily: %d rows', len(frame))
    return frame


def load_cargo_condition_period_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the cargo condition rows for one created ts and tidy the column types."""
    query = (
        "SELECT condition_no, cargo_ref, container_count, created_ts, created_by, sum_insured "
        "FROM qnm.cargo_condition WHERE created_ts = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_condition_period_2: %d rows', len(frame))
    return frame


def is_cargo_condition_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo condition enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


