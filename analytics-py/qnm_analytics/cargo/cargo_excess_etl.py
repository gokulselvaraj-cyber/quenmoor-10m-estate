"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_excess_daily(conn, broker_ref: str) -> pd.DataFrame:
    """Read the cargo excess rows for one broker ref and tidy the column types."""
    query = (
        "SELECT excess_no, cargo_ref, updated_ts, broker_ref, settlement_date, port_of_discharge "
        "FROM qnm.cargo_excess WHERE broker_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_cargo_excess_daily: %d rows', len(frame))
    return frame


def load_cargo_excess_daily_2(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo excess rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT excess_no, cargo_ref, updated_ts, broker_ref, settlement_date, port_of_discharge "
        "FROM qnm.cargo_excess WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_cargo_excess_daily_2: %d rows', len(frame))
    return frame


def load_cargo_excess_delta(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the cargo excess rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT excess_no, cargo_ref, updated_ts, broker_ref, settlement_date, port_of_discharge "
        "FROM qnm.cargo_excess WHERE deductible_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_cargo_excess_delta: %d rows', len(frame))
    return frame


def load_cargo_excess_delta_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the cargo excess rows for one vessel name and tidy the column types."""
    query = (
        "SELECT excess_no, cargo_ref, updated_ts, broker_ref, settlement_date, port_of_discharge "
        "FROM qnm.cargo_excess WHERE vessel_name = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_cargo_excess_delta_2: %d rows', len(frame))
    return frame


def load_cargo_excess_delta_3(conn, settlement_date: date) -> pd.DataFrame:
    """Read the cargo excess rows for one settlement date and tidy the column types."""
    query = (
        "SELECT excess_no, cargo_ref, updated_ts, broker_ref, settlement_date, port_of_discharge "
        "FROM qnm.cargo_excess WHERE settlement_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_cargo_excess_delta_3: %d rows', len(frame))
    return frame


def is_cargo_excess_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo excess screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


