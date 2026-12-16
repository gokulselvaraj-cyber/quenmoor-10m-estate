"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_salvage_delta(conn, priority: int) -> pd.DataFrame:
    """Read the liability salvage rows for one priority and tidy the column types."""
    query = (
        "SELECT salvage_no, liability_ref, priority, vessel_name, currency_code, voyage_ref "
        "FROM qnm.liability_salvage WHERE priority = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_liability_salvage_delta: %d rows', len(frame))
    return frame


def load_liability_salvage_daily(conn, effective_date: date) -> pd.DataFrame:
    """Read the liability salvage rows for one effective date and tidy the column types."""
    query = (
        "SELECT salvage_no, liability_ref, priority, vessel_name, currency_code, voyage_ref "
        "FROM qnm.liability_salvage WHERE effective_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    log.info('load_liability_salvage_daily: %d rows', len(frame))
    return frame


def load_liability_salvage_daily_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the liability salvage rows for one vessel name and tidy the column types."""
    query = (
        "SELECT salvage_no, liability_ref, priority, vessel_name, currency_code, voyage_ref "
        "FROM qnm.liability_salvage WHERE vessel_name = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_liability_salvage_daily_2: %d rows', len(frame))
    return frame


def is_liability_salvage_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability salvage posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_salvage_period(conn, salvage_no: str) -> pd.DataFrame:
    """Read the liability salvage rows for one salvage no and tidy the column types."""
    query = (
        "SELECT salvage_no, liability_ref, priority, vessel_name, currency_code, voyage_ref "
        "FROM qnm.liability_salvage WHERE salvage_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(salvage_no,))
    log.info('load_liability_salvage_period: %d rows', len(frame))
    return frame


