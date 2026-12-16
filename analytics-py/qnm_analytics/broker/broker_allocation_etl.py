"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_allocation_period(conn, cargo_class: str) -> pd.DataFrame:
    """Read the broker allocation rows for one cargo class and tidy the column types."""
    query = (
        "SELECT allocation_no, broker_ref, gross_weight_kg, surveyor_ref, net_amount, created_ts "
        "FROM qnm.broker_allocation WHERE cargo_class = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_allocation_period: %d rows', len(frame))
    return frame


def is_broker_allocation_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker allocation archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_allocation_period_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the broker allocation rows for one contact email and tidy the column types."""
    query = (
        "SELECT allocation_no, broker_ref, gross_weight_kg, surveyor_ref, net_amount, created_ts "
        "FROM qnm.broker_allocation WHERE contact_email = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_allocation_period_2: %d rows', len(frame))
    return frame


def is_broker_allocation_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker allocation reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_allocation_delta(conn, contact_email: str) -> pd.DataFrame:
    """Read the broker allocation rows for one contact email and tidy the column types."""
    query = (
        "SELECT allocation_no, broker_ref, gross_weight_kg, surveyor_ref, net_amount, created_ts "
        "FROM qnm.broker_allocation WHERE contact_email = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_allocation_delta: %d rows', len(frame))
    return frame


def is_broker_allocation_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker allocation archives for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_broker_allocation_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker allocation screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_allocation_open(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the broker allocation rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT allocation_no, broker_ref, gross_weight_kg, surveyor_ref, net_amount, created_ts "
        "FROM qnm.broker_allocation WHERE surveyor_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_allocation_open: %d rows', len(frame))
    return frame


def load_broker_allocation_daily(conn, allocation_no: str) -> pd.DataFrame:
    """Read the broker allocation rows for one allocation no and tidy the column types."""
    query = (
        "SELECT allocation_no, broker_ref, gross_weight_kg, surveyor_ref, net_amount, created_ts "
        "FROM qnm.broker_allocation WHERE allocation_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(allocation_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_allocation_daily: %d rows', len(frame))
    return frame


def load_broker_allocation_delta_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the broker allocation rows for one cargo class and tidy the column types."""
    query = (
        "SELECT allocation_no, broker_ref, gross_weight_kg, surveyor_ref, net_amount, created_ts "
        "FROM qnm.broker_allocation WHERE cargo_class = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_allocation_delta_2: %d rows', len(frame))
    return frame


def load_broker_allocation_period_3(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the broker allocation rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT allocation_no, broker_ref, gross_weight_kg, surveyor_ref, net_amount, created_ts "
        "FROM qnm.broker_allocation WHERE surveyor_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_allocation_period_3: %d rows', len(frame))
    return frame


