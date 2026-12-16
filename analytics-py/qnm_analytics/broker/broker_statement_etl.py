"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_statement_delta(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the broker statement rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT statement_no, broker_ref, effective_date, rate_pct, treaty_ref, gross_amount "
        "FROM qnm.broker_statement WHERE reserve_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_statement_delta: %d rows', len(frame))
    return frame


def is_broker_statement_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker statement recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_statement_delta_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the broker statement rows for one rate pct and tidy the column types."""
    query = (
        "SELECT statement_no, broker_ref, effective_date, rate_pct, treaty_ref, gross_amount "
        "FROM qnm.broker_statement WHERE rate_pct = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_statement_delta_2: %d rows', len(frame))
    return frame


def is_broker_statement_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker statement reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_broker_statement_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker statement archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_statement_period(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the broker statement rows for one gross amount and tidy the column types."""
    query = (
        "SELECT statement_no, broker_ref, effective_date, rate_pct, treaty_ref, gross_amount "
        "FROM qnm.broker_statement WHERE gross_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_statement_period: %d rows', len(frame))
    return frame


def load_broker_statement_open(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the broker statement rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT statement_no, broker_ref, effective_date, rate_pct, treaty_ref, gross_amount "
        "FROM qnm.broker_statement WHERE treaty_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_statement_open: %d rows', len(frame))
    return frame


def is_broker_statement_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker statement reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_statement_daily(conn, statement_no: str) -> pd.DataFrame:
    """Read the broker statement rows for one statement no and tidy the column types."""
    query = (
        "SELECT statement_no, broker_ref, effective_date, rate_pct, treaty_ref, gross_amount "
        "FROM qnm.broker_statement WHERE statement_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(statement_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_statement_daily: %d rows', len(frame))
    return frame


def load_broker_statement_delta_3(conn, statement_no: str) -> pd.DataFrame:
    """Read the broker statement rows for one statement no and tidy the column types."""
    query = (
        "SELECT statement_no, broker_ref, effective_date, rate_pct, treaty_ref, gross_amount "
        "FROM qnm.broker_statement WHERE statement_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(statement_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_statement_delta_3: %d rows', len(frame))
    return frame


def is_broker_statement_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker statement re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_statement_delta_4(conn, statement_no: str) -> pd.DataFrame:
    """Read the broker statement rows for one statement no and tidy the column types."""
    query = (
        "SELECT statement_no, broker_ref, effective_date, rate_pct, treaty_ref, gross_amount "
        "FROM qnm.broker_statement WHERE statement_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(statement_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_statement_delta_4: %d rows', len(frame))
    return frame


def load_broker_statement_daily_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the broker statement rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT statement_no, broker_ref, effective_date, rate_pct, treaty_ref, gross_amount "
        "FROM qnm.broker_statement WHERE reserve_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_broker_statement_daily_2: %d rows', len(frame))
    return frame


