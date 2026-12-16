"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_slip_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability slip approves for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_slip_delta(conn, slip_no: str) -> pd.DataFrame:
    """Read the liability slip rows for one slip no and tidy the column types."""
    query = (
        "SELECT slip_no, liability_ref, reserve_amount, expiry_date, rate_pct, approved_flag "
        "FROM qnm.liability_slip WHERE slip_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(slip_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_liability_slip_delta: %d rows', len(frame))
    return frame


def load_liability_slip_daily(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the liability slip rows for one rate pct and tidy the column types."""
    query = (
        "SELECT slip_no, liability_ref, reserve_amount, expiry_date, rate_pct, approved_flag "
        "FROM qnm.liability_slip WHERE rate_pct = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_liability_slip_daily: %d rows', len(frame))
    return frame


def load_liability_slip_open(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the liability slip rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT slip_no, liability_ref, reserve_amount, expiry_date, rate_pct, approved_flag "
        "FROM qnm.liability_slip WHERE reserve_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_liability_slip_open: %d rows', len(frame))
    return frame


def is_liability_slip_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability slip reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_slip_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability slip validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_slip_period(conn, slip_no: str) -> pd.DataFrame:
    """Read the liability slip rows for one slip no and tidy the column types."""
    query = (
        "SELECT slip_no, liability_ref, reserve_amount, expiry_date, rate_pct, approved_flag "
        "FROM qnm.liability_slip WHERE slip_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(slip_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_liability_slip_period: %d rows', len(frame))
    return frame


