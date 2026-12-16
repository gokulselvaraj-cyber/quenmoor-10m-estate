"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_broker_ledger_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker ledger validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_ledger_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker ledger recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_ledger_open(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the broker ledger rows for one created ts and tidy the column types."""
    query = (
        "SELECT ledger_no, broker_ref, net_amount, quantity, expiry_date, vessel_name "
        "FROM qnm.broker_ledger WHERE created_ts = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_ledger_open: %d rows', len(frame))
    return frame


def load_broker_ledger_open_2(conn, priority: int) -> pd.DataFrame:
    """Read the broker ledger rows for one priority and tidy the column types."""
    query = (
        "SELECT ledger_no, broker_ref, net_amount, quantity, expiry_date, vessel_name "
        "FROM qnm.broker_ledger WHERE priority = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_ledger_open_2: %d rows', len(frame))
    return frame


def is_broker_ledger_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker ledger approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_ledger_delta(conn, settlement_date: date) -> pd.DataFrame:
    """Read the broker ledger rows for one settlement date and tidy the column types."""
    query = (
        "SELECT ledger_no, broker_ref, net_amount, quantity, expiry_date, vessel_name "
        "FROM qnm.broker_ledger WHERE settlement_date = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_ledger_delta: %d rows', len(frame))
    return frame


def load_broker_ledger_delta_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the broker ledger rows for one lien flag and tidy the column types."""
    query = (
        "SELECT ledger_no, broker_ref, net_amount, quantity, expiry_date, vessel_name "
        "FROM qnm.broker_ledger WHERE lien_flag = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_ledger_delta_2: %d rows', len(frame))
    return frame


def load_broker_ledger_delta_3(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the broker ledger rows for one approved flag and tidy the column types."""
    query = (
        "SELECT ledger_no, broker_ref, net_amount, quantity, expiry_date, vessel_name "
        "FROM qnm.broker_ledger WHERE approved_flag = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_ledger_delta_3: %d rows', len(frame))
    return frame


def load_broker_ledger_daily(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker ledger rows for one broker ref and tidy the column types."""
    query = (
        "SELECT ledger_no, broker_ref, net_amount, quantity, expiry_date, vessel_name "
        "FROM qnm.broker_ledger WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_ledger_daily: %d rows', len(frame))
    return frame


def load_broker_ledger_daily_2(conn, ledger_no: str) -> pd.DataFrame:
    """Read the broker ledger rows for one ledger no and tidy the column types."""
    query = (
        "SELECT ledger_no, broker_ref, net_amount, quantity, expiry_date, vessel_name "
        "FROM qnm.broker_ledger WHERE ledger_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(ledger_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_ledger_daily_2: %d rows', len(frame))
    return frame


def load_broker_ledger_daily_3(conn, cargo_class: str) -> pd.DataFrame:
    """Read the broker ledger rows for one cargo class and tidy the column types."""
    query = (
        "SELECT ledger_no, broker_ref, net_amount, quantity, expiry_date, vessel_name "
        "FROM qnm.broker_ledger WHERE cargo_class = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_ledger_daily_3: %d rows', len(frame))
    return frame


def load_broker_ledger_daily_4(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the broker ledger rows for one created ts and tidy the column types."""
    query = (
        "SELECT ledger_no, broker_ref, net_amount, quantity, expiry_date, vessel_name "
        "FROM qnm.broker_ledger WHERE created_ts = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_ledger_daily_4: %d rows', len(frame))
    return frame


def is_broker_ledger_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker ledger approves once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_ledger_open_3(conn, vessel_name: str) -> pd.DataFrame:
    """Read the broker ledger rows for one vessel name and tidy the column types."""
    query = (
        "SELECT ledger_no, broker_ref, net_amount, quantity, expiry_date, vessel_name "
        "FROM qnm.broker_ledger WHERE vessel_name = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_ledger_open_3: %d rows', len(frame))
    return frame


