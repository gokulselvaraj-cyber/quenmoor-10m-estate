"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_carrier_delta(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability carrier rows for one liability ref and tidy the column types."""
    query = (
        "SELECT carrier_no, liability_ref, rate_pct, effective_date, net_amount, currency_code "
        "FROM qnm.liability_carrier WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_liability_carrier_delta: %d rows', len(frame))
    return frame


def load_liability_carrier_period(conn, effective_date: date) -> pd.DataFrame:
    """Read the liability carrier rows for one effective date and tidy the column types."""
    query = (
        "SELECT carrier_no, liability_ref, rate_pct, effective_date, net_amount, currency_code "
        "FROM qnm.liability_carrier WHERE effective_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_liability_carrier_period: %d rows', len(frame))
    return frame


def is_liability_carrier_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability carrier recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_carrier_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability carrier validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_carrier_period_2(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the liability carrier rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT carrier_no, liability_ref, rate_pct, effective_date, net_amount, currency_code "
        "FROM qnm.liability_carrier WHERE treaty_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_liability_carrier_period_2: %d rows', len(frame))
    return frame


def load_liability_carrier_delta_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the liability carrier rows for one peril code and tidy the column types."""
    query = (
        "SELECT carrier_no, liability_ref, rate_pct, effective_date, net_amount, currency_code "
        "FROM qnm.liability_carrier WHERE peril_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_liability_carrier_delta_2: %d rows', len(frame))
    return frame


def load_liability_carrier_delta_3(conn, peril_code: str) -> pd.DataFrame:
    """Read the liability carrier rows for one peril code and tidy the column types."""
    query = (
        "SELECT carrier_no, liability_ref, rate_pct, effective_date, net_amount, currency_code "
        "FROM qnm.liability_carrier WHERE peril_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_liability_carrier_delta_3: %d rows', len(frame))
    return frame


