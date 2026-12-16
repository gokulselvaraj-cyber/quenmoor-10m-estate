"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_reserve_delta(conn, reserve_no: str) -> pd.DataFrame:
    """Read the offshore reserve rows for one reserve no and tidy the column types."""
    query = (
        "SELECT reserve_no, offshore_ref, deductible_amount, rate_pct, contact_email, surveyor_ref "
        "FROM qnm.offshore_reserve WHERE reserve_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_no,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_offshore_reserve_delta: %d rows', len(frame))
    return frame


def load_offshore_reserve_open(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the offshore reserve rows for one created ts and tidy the column types."""
    query = (
        "SELECT reserve_no, offshore_ref, deductible_amount, rate_pct, contact_email, surveyor_ref "
        "FROM qnm.offshore_reserve WHERE created_ts = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_offshore_reserve_open: %d rows', len(frame))
    return frame


def is_offshore_reserve_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore reserve reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_reserve_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore reserve re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_reserve_delta_2(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore reserve rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT reserve_no, offshore_ref, deductible_amount, rate_pct, contact_email, surveyor_ref "
        "FROM qnm.offshore_reserve WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_offshore_reserve_delta_2: %d rows', len(frame))
    return frame


def load_offshore_reserve_period(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the offshore reserve rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT reserve_no, offshore_ref, deductible_amount, rate_pct, contact_email, surveyor_ref "
        "FROM qnm.offshore_reserve WHERE deductible_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_offshore_reserve_period: %d rows', len(frame))
    return frame


def load_offshore_reserve_period_2(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore reserve rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT reserve_no, offshore_ref, deductible_amount, rate_pct, contact_email, surveyor_ref "
        "FROM qnm.offshore_reserve WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_offshore_reserve_period_2: %d rows', len(frame))
    return frame


