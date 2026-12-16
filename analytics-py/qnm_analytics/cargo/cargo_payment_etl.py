"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_payment_delta(conn, remarks: str) -> pd.DataFrame:
    """Read the cargo payment rows for one remarks and tidy the column types."""
    query = (
        "SELECT payment_no, cargo_ref, port_of_loading, created_ts, rate_pct, quantity "
        "FROM qnm.cargo_payment WHERE remarks = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_cargo_payment_delta: %d rows', len(frame))
    return frame


def is_cargo_payment_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo payment posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_payment_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo payment screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_payment_open(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the cargo payment rows for one approved flag and tidy the column types."""
    query = (
        "SELECT payment_no, cargo_ref, port_of_loading, created_ts, rate_pct, quantity "
        "FROM qnm.cargo_payment WHERE approved_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_cargo_payment_open: %d rows', len(frame))
    return frame


def is_cargo_payment_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo payment flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


