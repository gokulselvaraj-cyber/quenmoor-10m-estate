"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_policy_delta(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the liability policy rows for one port of loading and tidy the column types."""
    query = (
        "SELECT policy_no, liability_ref, deductible_amount, surveyor_ref, currency_code, approved_flag "
        "FROM qnm.liability_policy WHERE port_of_loading = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_policy_delta: %d rows', len(frame))
    return frame


def load_liability_policy_delta_2(conn, policy_no: str) -> pd.DataFrame:
    """Read the liability policy rows for one policy no and tidy the column types."""
    query = (
        "SELECT policy_no, liability_ref, deductible_amount, surveyor_ref, currency_code, approved_flag "
        "FROM qnm.liability_policy WHERE policy_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(policy_no,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_policy_delta_2: %d rows', len(frame))
    return frame


def load_liability_policy_period(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the liability policy rows for one updated ts and tidy the column types."""
    query = (
        "SELECT policy_no, liability_ref, deductible_amount, surveyor_ref, currency_code, approved_flag "
        "FROM qnm.liability_policy WHERE updated_ts = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_policy_period: %d rows', len(frame))
    return frame


def is_liability_policy_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability policy reverses so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_policy_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability policy re-rates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_policy_daily(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the liability policy rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT policy_no, liability_ref, deductible_amount, surveyor_ref, currency_code, approved_flag "
        "FROM qnm.liability_policy WHERE voyage_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_policy_daily: %d rows', len(frame))
    return frame


