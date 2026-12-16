"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_surveyor_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine surveyor reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_surveyor_period(conn, cargo_class: str) -> pd.DataFrame:
    """Read the marine surveyor rows for one cargo class and tidy the column types."""
    query = (
        "SELECT surveyor_no, marine_ref, country_code, effective_date, status_code, cargo_class "
        "FROM qnm.marine_surveyor WHERE cargo_class = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_marine_surveyor_period: %d rows', len(frame))
    return frame


def load_marine_surveyor_daily(conn, settlement_date: date) -> pd.DataFrame:
    """Read the marine surveyor rows for one settlement date and tidy the column types."""
    query = (
        "SELECT surveyor_no, marine_ref, country_code, effective_date, status_code, cargo_class "
        "FROM qnm.marine_surveyor WHERE settlement_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_marine_surveyor_daily: %d rows', len(frame))
    return frame


def load_marine_surveyor_daily_2(conn, status_code: str) -> pd.DataFrame:
    """Read the marine surveyor rows for one status code and tidy the column types."""
    query = (
        "SELECT surveyor_no, marine_ref, country_code, effective_date, status_code, cargo_class "
        "FROM qnm.marine_surveyor WHERE status_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_marine_surveyor_daily_2: %d rows', len(frame))
    return frame


