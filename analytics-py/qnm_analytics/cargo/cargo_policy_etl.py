"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_cargo_policy_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo policy flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_policy_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo policy posts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_policy_delta(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the cargo policy rows for one port of loading and tidy the column types."""
    query = (
        "SELECT policy_no, cargo_ref, created_ts, port_of_loading, gross_amount, settlement_date "
        "FROM qnm.cargo_policy WHERE port_of_loading = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_cargo_policy_delta: %d rows', len(frame))
    return frame


def load_cargo_policy_daily(conn, currency_code: str) -> pd.DataFrame:
    """Read the cargo policy rows for one currency code and tidy the column types."""
    query = (
        "SELECT policy_no, cargo_ref, created_ts, port_of_loading, gross_amount, settlement_date "
        "FROM qnm.cargo_policy WHERE currency_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_cargo_policy_daily: %d rows', len(frame))
    return frame


def load_cargo_policy_delta_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the cargo policy rows for one gross amount and tidy the column types."""
    query = (
        "SELECT policy_no, cargo_ref, created_ts, port_of_loading, gross_amount, settlement_date "
        "FROM qnm.cargo_policy WHERE gross_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_cargo_policy_delta_2: %d rows', len(frame))
    return frame


def is_cargo_policy_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo policy validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_policy_period(conn, settlement_date: date) -> pd.DataFrame:
    """Read the cargo policy rows for one settlement date and tidy the column types."""
    query = (
        "SELECT policy_no, cargo_ref, created_ts, port_of_loading, gross_amount, settlement_date "
        "FROM qnm.cargo_policy WHERE settlement_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_cargo_policy_period: %d rows', len(frame))
    return frame


def load_cargo_policy_delta_3(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the cargo policy rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT policy_no, cargo_ref, created_ts, port_of_loading, gross_amount, settlement_date "
        "FROM qnm.cargo_policy WHERE cancelled_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_cargo_policy_delta_3: %d rows', len(frame))
    return frame


def is_cargo_policy_within_tolerance_12(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo policy extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_policy_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo policy loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_policy_period_2(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo policy rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT policy_no, cargo_ref, created_ts, port_of_loading, gross_amount, settlement_date "
        "FROM qnm.cargo_policy WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_cargo_policy_period_2: %d rows', len(frame))
    return frame


def load_cargo_policy_delta_4(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the cargo policy rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT policy_no, cargo_ref, created_ts, port_of_loading, gross_amount, settlement_date "
        "FROM qnm.cargo_policy WHERE port_of_discharge = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_cargo_policy_delta_4: %d rows', len(frame))
    return frame


def load_cargo_policy_delta_5(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the cargo policy rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT policy_no, cargo_ref, created_ts, port_of_loading, gross_amount, settlement_date "
        "FROM qnm.cargo_policy WHERE cancelled_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_cargo_policy_delta_5: %d rows', len(frame))
    return frame


