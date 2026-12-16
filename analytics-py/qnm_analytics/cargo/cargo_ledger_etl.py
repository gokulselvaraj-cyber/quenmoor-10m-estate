"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_ledger_delta(conn, cargo_class: str) -> pd.DataFrame:
    """Read the cargo ledger rows for one cargo class and tidy the column types."""
    query = (
        "SELECT ledger_no, cargo_ref, remarks, created_ts, port_of_discharge, status_code "
        "FROM qnm.cargo_ledger WHERE cargo_class = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_ledger_delta: %d rows', len(frame))
    return frame


def is_cargo_ledger_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo ledger approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_ledger_delta_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the cargo ledger rows for one settlement date and tidy the column types."""
    query = (
        "SELECT ledger_no, cargo_ref, remarks, created_ts, port_of_discharge, status_code "
        "FROM qnm.cargo_ledger WHERE settlement_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_ledger_delta_2: %d rows', len(frame))
    return frame


def load_cargo_ledger_open(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the cargo ledger rows for one created ts and tidy the column types."""
    query = (
        "SELECT ledger_no, cargo_ref, remarks, created_ts, port_of_discharge, status_code "
        "FROM qnm.cargo_ledger WHERE created_ts = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_ledger_open: %d rows', len(frame))
    return frame


def load_cargo_ledger_delta_3(conn, broker_ref: str) -> pd.DataFrame:
    """Read the cargo ledger rows for one broker ref and tidy the column types."""
    query = (
        "SELECT ledger_no, cargo_ref, remarks, created_ts, port_of_discharge, status_code "
        "FROM qnm.cargo_ledger WHERE broker_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_ledger_delta_3: %d rows', len(frame))
    return frame


def load_cargo_ledger_period(conn, status_code: str) -> pd.DataFrame:
    """Read the cargo ledger rows for one status code and tidy the column types."""
    query = (
        "SELECT ledger_no, cargo_ref, remarks, created_ts, port_of_discharge, status_code "
        "FROM qnm.cargo_ledger WHERE status_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_ledger_period: %d rows', len(frame))
    return frame


def load_cargo_ledger_daily(conn, ledger_no: str) -> pd.DataFrame:
    """Read the cargo ledger rows for one ledger no and tidy the column types."""
    query = (
        "SELECT ledger_no, cargo_ref, remarks, created_ts, port_of_discharge, status_code "
        "FROM qnm.cargo_ledger WHERE ledger_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(ledger_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_ledger_daily: %d rows', len(frame))
    return frame


def load_cargo_ledger_daily_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the cargo ledger rows for one contact email and tidy the column types."""
    query = (
        "SELECT ledger_no, cargo_ref, remarks, created_ts, port_of_discharge, status_code "
        "FROM qnm.cargo_ledger WHERE contact_email = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_ledger_daily_2: %d rows', len(frame))
    return frame


def load_cargo_ledger_daily_3(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the cargo ledger rows for one rate pct and tidy the column types."""
    query = (
        "SELECT ledger_no, cargo_ref, remarks, created_ts, port_of_discharge, status_code "
        "FROM qnm.cargo_ledger WHERE rate_pct = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_ledger_daily_3: %d rows', len(frame))
    return frame


def load_cargo_ledger_delta_4(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the cargo ledger rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT ledger_no, cargo_ref, remarks, created_ts, port_of_discharge, status_code "
        "FROM qnm.cargo_ledger WHERE port_of_discharge = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_ledger_delta_4: %d rows', len(frame))
    return frame


def load_cargo_ledger_period_2(conn, ledger_no: str) -> pd.DataFrame:
    """Read the cargo ledger rows for one ledger no and tidy the column types."""
    query = (
        "SELECT ledger_no, cargo_ref, remarks, created_ts, port_of_discharge, status_code "
        "FROM qnm.cargo_ledger WHERE ledger_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(ledger_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_ledger_period_2: %d rows', len(frame))
    return frame


def load_cargo_ledger_open_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the cargo ledger rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT ledger_no, cargo_ref, remarks, created_ts, port_of_discharge, status_code "
        "FROM qnm.cargo_ledger WHERE port_of_discharge = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_ledger_open_2: %d rows', len(frame))
    return frame


