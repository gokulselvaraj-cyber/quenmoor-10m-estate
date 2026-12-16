"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_quote_daily(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker quote rows for one broker ref and tidy the column types."""
    query = (
        "SELECT quote_no, broker_ref, effective_date, reserve_amount, treaty_ref, gross_amount "
        "FROM qnm.broker_quote WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_quote_daily: %d rows', len(frame))
    return frame


def load_broker_quote_daily_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker quote rows for one broker ref and tidy the column types."""
    query = (
        "SELECT quote_no, broker_ref, effective_date, reserve_amount, treaty_ref, gross_amount "
        "FROM qnm.broker_quote WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_quote_daily_2: %d rows', len(frame))
    return frame


def load_broker_quote_delta(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the broker quote rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT quote_no, broker_ref, effective_date, reserve_amount, treaty_ref, gross_amount "
        "FROM qnm.broker_quote WHERE treaty_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_quote_delta: %d rows', len(frame))
    return frame


def is_broker_quote_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker quote approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_quote_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker quote archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_quote_period(conn, priority: int) -> pd.DataFrame:
    """Read the broker quote rows for one priority and tidy the column types."""
    query = (
        "SELECT quote_no, broker_ref, effective_date, reserve_amount, treaty_ref, gross_amount "
        "FROM qnm.broker_quote WHERE priority = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_quote_period: %d rows', len(frame))
    return frame


def load_broker_quote_open(conn, effective_date: date) -> pd.DataFrame:
    """Read the broker quote rows for one effective date and tidy the column types."""
    query = (
        "SELECT quote_no, broker_ref, effective_date, reserve_amount, treaty_ref, gross_amount "
        "FROM qnm.broker_quote WHERE effective_date = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_quote_open: %d rows', len(frame))
    return frame


