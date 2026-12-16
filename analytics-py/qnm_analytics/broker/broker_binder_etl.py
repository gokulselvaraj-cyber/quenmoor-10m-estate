"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_binder_delta(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the broker binder rows for one updated ts and tidy the column types."""
    query = (
        "SELECT binder_no, broker_ref, currency_code, reserve_amount, tax_amount, line_count "
        "FROM qnm.broker_binder WHERE updated_ts = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_broker_binder_delta: %d rows', len(frame))
    return frame


def load_broker_binder_delta_2(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the broker binder rows for one updated ts and tidy the column types."""
    query = (
        "SELECT binder_no, broker_ref, currency_code, reserve_amount, tax_amount, line_count "
        "FROM qnm.broker_binder WHERE updated_ts = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_broker_binder_delta_2: %d rows', len(frame))
    return frame


def is_broker_binder_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker binder archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_binder_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker binder reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_binder_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker binder validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_binder_daily(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the broker binder rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT binder_no, broker_ref, currency_code, reserve_amount, tax_amount, line_count "
        "FROM qnm.broker_binder WHERE reserve_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_broker_binder_daily: %d rows', len(frame))
    return frame


def load_broker_binder_daily_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the broker binder rows for one vessel name and tidy the column types."""
    query = (
        "SELECT binder_no, broker_ref, currency_code, reserve_amount, tax_amount, line_count "
        "FROM qnm.broker_binder WHERE vessel_name = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_broker_binder_daily_2: %d rows', len(frame))
    return frame


def is_broker_binder_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker binder allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_binder_daily_3(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the broker binder rows for one tax amount and tidy the column types."""
    query = (
        "SELECT binder_no, broker_ref, currency_code, reserve_amount, tax_amount, line_count "
        "FROM qnm.broker_binder WHERE tax_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_broker_binder_daily_3: %d rows', len(frame))
    return frame


def load_broker_binder_daily_4(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the broker binder rows for one tax amount and tidy the column types."""
    query = (
        "SELECT binder_no, broker_ref, currency_code, reserve_amount, tax_amount, line_count "
        "FROM qnm.broker_binder WHERE tax_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_broker_binder_daily_4: %d rows', len(frame))
    return frame


