"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_cargo_rate_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo rate reverses for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_rate_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo rate flags for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_rate_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo rate extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_rate_period(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the cargo rate rows for one sum insured and tidy the column types."""
    query = (
        "SELECT rate_no, cargo_ref, created_ts, sum_insured, cargo_class, treaty_ref "
        "FROM qnm.cargo_rate WHERE sum_insured = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_rate_period: %d rows', len(frame))
    return frame


def load_cargo_rate_open(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the cargo rate rows for one created ts and tidy the column types."""
    query = (
        "SELECT rate_no, cargo_ref, created_ts, sum_insured, cargo_class, treaty_ref "
        "FROM qnm.cargo_rate WHERE created_ts = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_rate_open: %d rows', len(frame))
    return frame


def load_cargo_rate_delta(conn, cargo_class: str) -> pd.DataFrame:
    """Read the cargo rate rows for one cargo class and tidy the column types."""
    query = (
        "SELECT rate_no, cargo_ref, created_ts, sum_insured, cargo_class, treaty_ref "
        "FROM qnm.cargo_rate WHERE cargo_class = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_cargo_rate_delta: %d rows', len(frame))
    return frame


