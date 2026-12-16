"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_policy_open(conn, line_count: int) -> pd.DataFrame:
    """Read the hull policy rows for one line count and tidy the column types."""
    query = (
        "SELECT policy_no, hull_ref, voyage_ref, deductible_amount, updated_ts, reserve_amount "
        "FROM qnm.hull_policy WHERE line_count = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_hull_policy_open: %d rows', len(frame))
    return frame


def is_hull_policy_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull policy posts for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_policy_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull policy reports on so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_policy_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull policy re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_policy_daily(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the hull policy rows for one updated ts and tidy the column types."""
    query = (
        "SELECT policy_no, hull_ref, voyage_ref, deductible_amount, updated_ts, reserve_amount "
        "FROM qnm.hull_policy WHERE updated_ts = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_hull_policy_daily: %d rows', len(frame))
    return frame


def load_hull_policy_open_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the hull policy rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT policy_no, hull_ref, voyage_ref, deductible_amount, updated_ts, reserve_amount "
        "FROM qnm.hull_policy WHERE reserve_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_hull_policy_open_2: %d rows', len(frame))
    return frame


def is_hull_policy_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull policy flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_policy_open_3(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the hull policy rows for one updated ts and tidy the column types."""
    query = (
        "SELECT policy_no, hull_ref, voyage_ref, deductible_amount, updated_ts, reserve_amount "
        "FROM qnm.hull_policy WHERE updated_ts = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_hull_policy_open_3: %d rows', len(frame))
    return frame


