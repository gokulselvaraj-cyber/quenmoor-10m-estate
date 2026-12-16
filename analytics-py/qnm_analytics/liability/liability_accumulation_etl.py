"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_accumulation_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability accumulation approves for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_accumulation_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability accumulation archives for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_accumulation_daily(conn, broker_ref: str) -> pd.DataFrame:
    """Read the liability accumulation rows for one broker ref and tidy the column types."""
    query = (
        "SELECT accumulation_no, liability_ref, created_by, approved_flag, cancelled_flag, vessel_name "
        "FROM qnm.liability_accumulation WHERE broker_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_liability_accumulation_daily: %d rows', len(frame))
    return frame


def load_liability_accumulation_period(conn, priority: int) -> pd.DataFrame:
    """Read the liability accumulation rows for one priority and tidy the column types."""
    query = (
        "SELECT accumulation_no, liability_ref, created_by, approved_flag, cancelled_flag, vessel_name "
        "FROM qnm.liability_accumulation WHERE priority = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_liability_accumulation_period: %d rows', len(frame))
    return frame


def load_liability_accumulation_daily_2(conn, created_by: str) -> pd.DataFrame:
    """Read the liability accumulation rows for one created by and tidy the column types."""
    query = (
        "SELECT accumulation_no, liability_ref, created_by, approved_flag, cancelled_flag, vessel_name "
        "FROM qnm.liability_accumulation WHERE created_by = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_liability_accumulation_daily_2: %d rows', len(frame))
    return frame


def load_liability_accumulation_open(conn, line_count: int) -> pd.DataFrame:
    """Read the liability accumulation rows for one line count and tidy the column types."""
    query = (
        "SELECT accumulation_no, liability_ref, created_by, approved_flag, cancelled_flag, vessel_name "
        "FROM qnm.liability_accumulation WHERE line_count = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_liability_accumulation_open: %d rows', len(frame))
    return frame


