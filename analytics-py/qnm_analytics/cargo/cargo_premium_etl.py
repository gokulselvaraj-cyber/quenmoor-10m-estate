"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_premium_delta(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the cargo premium rows for one created ts and tidy the column types."""
    query = (
        "SELECT premium_no, cargo_ref, created_ts, priority, line_count, port_of_discharge "
        "FROM qnm.cargo_premium WHERE created_ts = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_premium_delta: %d rows', len(frame))
    return frame


def load_cargo_premium_period(conn, priority: int) -> pd.DataFrame:
    """Read the cargo premium rows for one priority and tidy the column types."""
    query = (
        "SELECT premium_no, cargo_ref, created_ts, priority, line_count, port_of_discharge "
        "FROM qnm.cargo_premium WHERE priority = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_premium_period: %d rows', len(frame))
    return frame


def is_cargo_premium_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo premium reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_premium_delta_2(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo premium rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT premium_no, cargo_ref, created_ts, priority, line_count, port_of_discharge "
        "FROM qnm.cargo_premium WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_premium_delta_2: %d rows', len(frame))
    return frame


def load_cargo_premium_delta_3(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the cargo premium rows for one sum insured and tidy the column types."""
    query = (
        "SELECT premium_no, cargo_ref, created_ts, priority, line_count, port_of_discharge "
        "FROM qnm.cargo_premium WHERE sum_insured = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_premium_delta_3: %d rows', len(frame))
    return frame


def is_cargo_premium_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo premium validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_premium_open(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the cargo premium rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT premium_no, cargo_ref, created_ts, priority, line_count, port_of_discharge "
        "FROM qnm.cargo_premium WHERE port_of_discharge = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_premium_open: %d rows', len(frame))
    return frame


def is_cargo_premium_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo premium approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_premium_period_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the cargo premium rows for one sum insured and tidy the column types."""
    query = (
        "SELECT premium_no, cargo_ref, created_ts, priority, line_count, port_of_discharge "
        "FROM qnm.cargo_premium WHERE sum_insured = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_premium_period_2: %d rows', len(frame))
    return frame


def load_cargo_premium_open_2(conn, priority: int) -> pd.DataFrame:
    """Read the cargo premium rows for one priority and tidy the column types."""
    query = (
        "SELECT premium_no, cargo_ref, created_ts, priority, line_count, port_of_discharge "
        "FROM qnm.cargo_premium WHERE priority = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_premium_open_2: %d rows', len(frame))
    return frame


def load_cargo_premium_period_3(conn, remarks: str) -> pd.DataFrame:
    """Read the cargo premium rows for one remarks and tidy the column types."""
    query = (
        "SELECT premium_no, cargo_ref, created_ts, priority, line_count, port_of_discharge "
        "FROM qnm.cargo_premium WHERE remarks = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_premium_period_3: %d rows', len(frame))
    return frame


def load_cargo_premium_period_4(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo premium rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT premium_no, cargo_ref, created_ts, priority, line_count, port_of_discharge "
        "FROM qnm.cargo_premium WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_premium_period_4: %d rows', len(frame))
    return frame


