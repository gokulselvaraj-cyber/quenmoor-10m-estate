"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_broker_instalment_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker instalment reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_instalment_open(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker instalment rows for one broker ref and tidy the column types."""
    query = (
        "SELECT instalment_no, broker_ref, quantity, updated_ts, gross_amount, currency_code "
        "FROM qnm.broker_instalment WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_instalment_open: %d rows', len(frame))
    return frame


def is_broker_instalment_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker instalment loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_instalment_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker instalment approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_instalment_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker instalment reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_instalment_daily(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the broker instalment rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT instalment_no, broker_ref, quantity, updated_ts, gross_amount, currency_code "
        "FROM qnm.broker_instalment WHERE deductible_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_instalment_daily: %d rows', len(frame))
    return frame


def load_broker_instalment_open_2(conn, quantity: int) -> pd.DataFrame:
    """Read the broker instalment rows for one quantity and tidy the column types."""
    query = (
        "SELECT instalment_no, broker_ref, quantity, updated_ts, gross_amount, currency_code "
        "FROM qnm.broker_instalment WHERE quantity = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_instalment_open_2: %d rows', len(frame))
    return frame


