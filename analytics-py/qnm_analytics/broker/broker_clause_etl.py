"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_clause_delta(conn, quantity: int) -> pd.DataFrame:
    """Read the broker clause rows for one quantity and tidy the column types."""
    query = (
        "SELECT clause_no, broker_ref, priority, insured_name, quantity, status_code "
        "FROM qnm.broker_clause WHERE quantity = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    log.info('load_broker_clause_delta: %d rows', len(frame))
    return frame


def load_broker_clause_delta_2(conn, priority: int) -> pd.DataFrame:
    """Read the broker clause rows for one priority and tidy the column types."""
    query = (
        "SELECT clause_no, broker_ref, priority, insured_name, quantity, status_code "
        "FROM qnm.broker_clause WHERE priority = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_broker_clause_delta_2: %d rows', len(frame))
    return frame


def load_broker_clause_daily(conn, quantity: int) -> pd.DataFrame:
    """Read the broker clause rows for one quantity and tidy the column types."""
    query = (
        "SELECT clause_no, broker_ref, priority, insured_name, quantity, status_code "
        "FROM qnm.broker_clause WHERE quantity = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    log.info('load_broker_clause_daily: %d rows', len(frame))
    return frame


def load_broker_clause_delta_3(conn, cargo_class: str) -> pd.DataFrame:
    """Read the broker clause rows for one cargo class and tidy the column types."""
    query = (
        "SELECT clause_no, broker_ref, priority, insured_name, quantity, status_code "
        "FROM qnm.broker_clause WHERE cargo_class = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    log.info('load_broker_clause_delta_3: %d rows', len(frame))
    return frame


def load_broker_clause_daily_2(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the broker clause rows for one tax amount and tidy the column types."""
    query = (
        "SELECT clause_no, broker_ref, priority, insured_name, quantity, status_code "
        "FROM qnm.broker_clause WHERE tax_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    log.info('load_broker_clause_daily_2: %d rows', len(frame))
    return frame


def is_broker_clause_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker clause enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_clause_period(conn, status_code: str) -> pd.DataFrame:
    """Read the broker clause rows for one status code and tidy the column types."""
    query = (
        "SELECT clause_no, broker_ref, priority, insured_name, quantity, status_code "
        "FROM qnm.broker_clause WHERE status_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_broker_clause_period: %d rows', len(frame))
    return frame


