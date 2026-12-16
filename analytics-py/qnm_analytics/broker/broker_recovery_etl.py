"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_recovery_daily(conn, recovery_no: str) -> pd.DataFrame:
    """Read the broker recovery rows for one recovery no and tidy the column types."""
    query = (
        "SELECT recovery_no, broker_ref, rate_pct, surveyor_ref, effective_date, port_of_loading "
        "FROM qnm.broker_recovery WHERE recovery_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(recovery_no,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_recovery_daily: %d rows', len(frame))
    return frame


def load_broker_recovery_open(conn, recovery_no: str) -> pd.DataFrame:
    """Read the broker recovery rows for one recovery no and tidy the column types."""
    query = (
        "SELECT recovery_no, broker_ref, rate_pct, surveyor_ref, effective_date, port_of_loading "
        "FROM qnm.broker_recovery WHERE recovery_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(recovery_no,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_recovery_open: %d rows', len(frame))
    return frame


def is_broker_recovery_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker recovery enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_recovery_delta(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the broker recovery rows for one rate pct and tidy the column types."""
    query = (
        "SELECT recovery_no, broker_ref, rate_pct, surveyor_ref, effective_date, port_of_loading "
        "FROM qnm.broker_recovery WHERE rate_pct = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_recovery_delta: %d rows', len(frame))
    return frame


def load_broker_recovery_open_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the broker recovery rows for one port of loading and tidy the column types."""
    query = (
        "SELECT recovery_no, broker_ref, rate_pct, surveyor_ref, effective_date, port_of_loading "
        "FROM qnm.broker_recovery WHERE port_of_loading = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_recovery_open_2: %d rows', len(frame))
    return frame


def load_broker_recovery_delta_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the broker recovery rows for one gross amount and tidy the column types."""
    query = (
        "SELECT recovery_no, broker_ref, rate_pct, surveyor_ref, effective_date, port_of_loading "
        "FROM qnm.broker_recovery WHERE gross_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_recovery_delta_2: %d rows', len(frame))
    return frame


def is_broker_recovery_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker recovery extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_recovery_delta_3(conn, effective_date: date) -> pd.DataFrame:
    """Read the broker recovery rows for one effective date and tidy the column types."""
    query = (
        "SELECT recovery_no, broker_ref, rate_pct, surveyor_ref, effective_date, port_of_loading "
        "FROM qnm.broker_recovery WHERE effective_date = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_recovery_delta_3: %d rows', len(frame))
    return frame


def load_broker_recovery_delta_4(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the broker recovery rows for one rate pct and tidy the column types."""
    query = (
        "SELECT recovery_no, broker_ref, rate_pct, surveyor_ref, effective_date, port_of_loading "
        "FROM qnm.broker_recovery WHERE rate_pct = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_recovery_delta_4: %d rows', len(frame))
    return frame


def load_broker_recovery_delta_5(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the broker recovery rows for one port of loading and tidy the column types."""
    query = (
        "SELECT recovery_no, broker_ref, rate_pct, surveyor_ref, effective_date, port_of_loading "
        "FROM qnm.broker_recovery WHERE port_of_loading = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_recovery_delta_5: %d rows', len(frame))
    return frame


def load_broker_recovery_daily_2(conn, remarks: str) -> pd.DataFrame:
    """Read the broker recovery rows for one remarks and tidy the column types."""
    query = (
        "SELECT recovery_no, broker_ref, rate_pct, surveyor_ref, effective_date, port_of_loading "
        "FROM qnm.broker_recovery WHERE remarks = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_broker_recovery_daily_2: %d rows', len(frame))
    return frame


