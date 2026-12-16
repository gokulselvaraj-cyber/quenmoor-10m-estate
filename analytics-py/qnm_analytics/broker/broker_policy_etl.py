"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_broker_policy_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker policy screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_policy_delta(conn, cargo_class: str) -> pd.DataFrame:
    """Read the broker policy rows for one cargo class and tidy the column types."""
    query = (
        "SELECT policy_no, broker_ref, status_code, created_by, expiry_date, sum_insured "
        "FROM qnm.broker_policy WHERE cargo_class = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_policy_delta: %d rows', len(frame))
    return frame


def load_broker_policy_daily(conn, line_count: int) -> pd.DataFrame:
    """Read the broker policy rows for one line count and tidy the column types."""
    query = (
        "SELECT policy_no, broker_ref, status_code, created_by, expiry_date, sum_insured "
        "FROM qnm.broker_policy WHERE line_count = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_policy_daily: %d rows', len(frame))
    return frame


def load_broker_policy_daily_2(conn, remarks: str) -> pd.DataFrame:
    """Read the broker policy rows for one remarks and tidy the column types."""
    query = (
        "SELECT policy_no, broker_ref, status_code, created_by, expiry_date, sum_insured "
        "FROM qnm.broker_policy WHERE remarks = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_policy_daily_2: %d rows', len(frame))
    return frame


def is_broker_policy_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker policy flags when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_policy_delta_2(conn, line_count: int) -> pd.DataFrame:
    """Read the broker policy rows for one line count and tidy the column types."""
    query = (
        "SELECT policy_no, broker_ref, status_code, created_by, expiry_date, sum_insured "
        "FROM qnm.broker_policy WHERE line_count = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_policy_delta_2: %d rows', len(frame))
    return frame


def load_broker_policy_delta_3(conn, contact_email: str) -> pd.DataFrame:
    """Read the broker policy rows for one contact email and tidy the column types."""
    query = (
        "SELECT policy_no, broker_ref, status_code, created_by, expiry_date, sum_insured "
        "FROM qnm.broker_policy WHERE contact_email = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_policy_delta_3: %d rows', len(frame))
    return frame


