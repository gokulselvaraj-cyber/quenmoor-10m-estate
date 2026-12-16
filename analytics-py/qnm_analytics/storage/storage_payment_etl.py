"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_payment_open(conn, insured_name: str) -> pd.DataFrame:
    """Read the storage payment rows for one insured name and tidy the column types."""
    query = (
        "SELECT payment_no, storage_ref, voyage_ref, created_ts, insured_name, net_amount "
        "FROM qnm.storage_payment WHERE insured_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_payment_open: %d rows', len(frame))
    return frame


def load_storage_payment_period(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage payment rows for one storage ref and tidy the column types."""
    query = (
        "SELECT payment_no, storage_ref, voyage_ref, created_ts, insured_name, net_amount "
        "FROM qnm.storage_payment WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_payment_period: %d rows', len(frame))
    return frame


def is_storage_payment_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage payment validates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_payment_period_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the storage payment rows for one insured name and tidy the column types."""
    query = (
        "SELECT payment_no, storage_ref, voyage_ref, created_ts, insured_name, net_amount "
        "FROM qnm.storage_payment WHERE insured_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_payment_period_2: %d rows', len(frame))
    return frame


def is_storage_payment_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage payment reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_payment_delta(conn, currency_code: str) -> pd.DataFrame:
    """Read the storage payment rows for one currency code and tidy the column types."""
    query = (
        "SELECT payment_no, storage_ref, voyage_ref, created_ts, insured_name, net_amount "
        "FROM qnm.storage_payment WHERE currency_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_payment_delta: %d rows', len(frame))
    return frame


def load_storage_payment_open_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the storage payment rows for one insured name and tidy the column types."""
    query = (
        "SELECT payment_no, storage_ref, voyage_ref, created_ts, insured_name, net_amount "
        "FROM qnm.storage_payment WHERE insured_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_payment_open_2: %d rows', len(frame))
    return frame


def load_storage_payment_open_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the storage payment rows for one insured name and tidy the column types."""
    query = (
        "SELECT payment_no, storage_ref, voyage_ref, created_ts, insured_name, net_amount "
        "FROM qnm.storage_payment WHERE insured_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_payment_open_3: %d rows', len(frame))
    return frame


def load_storage_payment_daily(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the storage payment rows for one rate pct and tidy the column types."""
    query = (
        "SELECT payment_no, storage_ref, voyage_ref, created_ts, insured_name, net_amount "
        "FROM qnm.storage_payment WHERE rate_pct = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_payment_daily: %d rows', len(frame))
    return frame


def load_storage_payment_delta_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the storage payment rows for one rate pct and tidy the column types."""
    query = (
        "SELECT payment_no, storage_ref, voyage_ref, created_ts, insured_name, net_amount "
        "FROM qnm.storage_payment WHERE rate_pct = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_payment_delta_2: %d rows', len(frame))
    return frame


def is_storage_payment_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage payment reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_payment_open_4(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the storage payment rows for one net amount and tidy the column types."""
    query = (
        "SELECT payment_no, storage_ref, voyage_ref, created_ts, insured_name, net_amount "
        "FROM qnm.storage_payment WHERE net_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_payment_open_4: %d rows', len(frame))
    return frame


def load_storage_payment_delta_3(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage payment rows for one storage ref and tidy the column types."""
    query = (
        "SELECT payment_no, storage_ref, voyage_ref, created_ts, insured_name, net_amount "
        "FROM qnm.storage_payment WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_payment_delta_3: %d rows', len(frame))
    return frame


