"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_limit_period(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the broker limit rows for one rate pct and tidy the column types."""
    query = (
        "SELECT limit_no, broker_ref, reserve_amount, rate_pct, tax_amount, quantity "
        "FROM qnm.broker_limit WHERE rate_pct = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_broker_limit_period: %d rows', len(frame))
    return frame


def is_broker_limit_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker limit allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_limit_daily(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the broker limit rows for one tax amount and tidy the column types."""
    query = (
        "SELECT limit_no, broker_ref, reserve_amount, rate_pct, tax_amount, quantity "
        "FROM qnm.broker_limit WHERE tax_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_broker_limit_daily: %d rows', len(frame))
    return frame


def is_broker_limit_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker limit screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_limit_daily_2(conn, limit_no: str) -> pd.DataFrame:
    """Read the broker limit rows for one limit no and tidy the column types."""
    query = (
        "SELECT limit_no, broker_ref, reserve_amount, rate_pct, tax_amount, quantity "
        "FROM qnm.broker_limit WHERE limit_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(limit_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_broker_limit_daily_2: %d rows', len(frame))
    return frame


