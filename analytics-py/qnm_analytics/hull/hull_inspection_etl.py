"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_inspection_daily(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the hull inspection rows for one tax amount and tidy the column types."""
    query = (
        "SELECT inspection_no, hull_ref, priority, created_ts, approved_flag, deductible_amount "
        "FROM qnm.hull_inspection WHERE tax_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_inspection_daily: %d rows', len(frame))
    return frame


def load_hull_inspection_period(conn, expiry_date: date) -> pd.DataFrame:
    """Read the hull inspection rows for one expiry date and tidy the column types."""
    query = (
        "SELECT inspection_no, hull_ref, priority, created_ts, approved_flag, deductible_amount "
        "FROM qnm.hull_inspection WHERE expiry_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_inspection_period: %d rows', len(frame))
    return frame


def is_hull_inspection_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull inspection screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_inspection_daily_2(conn, inspection_no: str) -> pd.DataFrame:
    """Read the hull inspection rows for one inspection no and tidy the column types."""
    query = (
        "SELECT inspection_no, hull_ref, priority, created_ts, approved_flag, deductible_amount "
        "FROM qnm.hull_inspection WHERE inspection_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(inspection_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_inspection_daily_2: %d rows', len(frame))
    return frame


def load_hull_inspection_period_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the hull inspection rows for one effective date and tidy the column types."""
    query = (
        "SELECT inspection_no, hull_ref, priority, created_ts, approved_flag, deductible_amount "
        "FROM qnm.hull_inspection WHERE effective_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_inspection_period_2: %d rows', len(frame))
    return frame


def load_hull_inspection_daily_3(conn, priority: int) -> pd.DataFrame:
    """Read the hull inspection rows for one priority and tidy the column types."""
    query = (
        "SELECT inspection_no, hull_ref, priority, created_ts, approved_flag, deductible_amount "
        "FROM qnm.hull_inspection WHERE priority = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_inspection_daily_3: %d rows', len(frame))
    return frame


