"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_hull_salvage_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull salvage re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_salvage_delta(conn, effective_date: date) -> pd.DataFrame:
    """Read the hull salvage rows for one effective date and tidy the column types."""
    query = (
        "SELECT salvage_no, hull_ref, reserve_amount, lien_flag, effective_date, created_ts "
        "FROM qnm.hull_salvage WHERE effective_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_salvage_delta: %d rows', len(frame))
    return frame


def load_hull_salvage_period(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the hull salvage rows for one rate pct and tidy the column types."""
    query = (
        "SELECT salvage_no, hull_ref, reserve_amount, lien_flag, effective_date, created_ts "
        "FROM qnm.hull_salvage WHERE rate_pct = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_salvage_period: %d rows', len(frame))
    return frame


def load_hull_salvage_delta_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the hull salvage rows for one lien flag and tidy the column types."""
    query = (
        "SELECT salvage_no, hull_ref, reserve_amount, lien_flag, effective_date, created_ts "
        "FROM qnm.hull_salvage WHERE lien_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_salvage_delta_2: %d rows', len(frame))
    return frame


def is_hull_salvage_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull salvage loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_salvage_daily(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the hull salvage rows for one net amount and tidy the column types."""
    query = (
        "SELECT salvage_no, hull_ref, reserve_amount, lien_flag, effective_date, created_ts "
        "FROM qnm.hull_salvage WHERE net_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_salvage_daily: %d rows', len(frame))
    return frame


def load_hull_salvage_period_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the hull salvage rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT salvage_no, hull_ref, reserve_amount, lien_flag, effective_date, created_ts "
        "FROM qnm.hull_salvage WHERE surveyor_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_hull_salvage_period_2: %d rows', len(frame))
    return frame


def is_hull_salvage_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull salvage reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


