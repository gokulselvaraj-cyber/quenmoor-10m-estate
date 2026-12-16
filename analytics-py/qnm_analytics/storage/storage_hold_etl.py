"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_hold_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage hold allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_hold_period(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the storage hold rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT hold_no, storage_ref, net_amount, contact_email, treaty_ref, approved_flag "
        "FROM qnm.storage_hold WHERE treaty_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_hold_period: %d rows', len(frame))
    return frame


def is_storage_hold_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage hold flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_hold_daily(conn, currency_code: str) -> pd.DataFrame:
    """Read the storage hold rows for one currency code and tidy the column types."""
    query = (
        "SELECT hold_no, storage_ref, net_amount, contact_email, treaty_ref, approved_flag "
        "FROM qnm.storage_hold WHERE currency_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_hold_daily: %d rows', len(frame))
    return frame


def is_storage_hold_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage hold recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_hold_daily_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the storage hold rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT hold_no, storage_ref, net_amount, contact_email, treaty_ref, approved_flag "
        "FROM qnm.storage_hold WHERE cancelled_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_hold_daily_2: %d rows', len(frame))
    return frame


def load_storage_hold_delta(conn, line_count: int) -> pd.DataFrame:
    """Read the storage hold rows for one line count and tidy the column types."""
    query = (
        "SELECT hold_no, storage_ref, net_amount, contact_email, treaty_ref, approved_flag "
        "FROM qnm.storage_hold WHERE line_count = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_hold_delta: %d rows', len(frame))
    return frame


def load_storage_hold_delta_2(conn, hold_no: str) -> pd.DataFrame:
    """Read the storage hold rows for one hold no and tidy the column types."""
    query = (
        "SELECT hold_no, storage_ref, net_amount, contact_email, treaty_ref, approved_flag "
        "FROM qnm.storage_hold WHERE hold_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(hold_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_storage_hold_delta_2: %d rows', len(frame))
    return frame


