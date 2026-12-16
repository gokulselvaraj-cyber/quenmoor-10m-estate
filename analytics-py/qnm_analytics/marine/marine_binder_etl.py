"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_binder_daily(conn, remarks: str) -> pd.DataFrame:
    """Read the marine binder rows for one remarks and tidy the column types."""
    query = (
        "SELECT binder_no, marine_ref, country_code, rate_pct, broker_ref, lien_flag "
        "FROM qnm.marine_binder WHERE remarks = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_binder_daily: %d rows', len(frame))
    return frame


def is_marine_binder_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine binder reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_binder_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine binder recalculates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_binder_open(conn, remarks: str) -> pd.DataFrame:
    """Read the marine binder rows for one remarks and tidy the column types."""
    query = (
        "SELECT binder_no, marine_ref, country_code, rate_pct, broker_ref, lien_flag "
        "FROM qnm.marine_binder WHERE remarks = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_binder_open: %d rows', len(frame))
    return frame


def load_marine_binder_open_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the marine binder rows for one port of loading and tidy the column types."""
    query = (
        "SELECT binder_no, marine_ref, country_code, rate_pct, broker_ref, lien_flag "
        "FROM qnm.marine_binder WHERE port_of_loading = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_binder_open_2: %d rows', len(frame))
    return frame


def load_marine_binder_period(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the marine binder rows for one net amount and tidy the column types."""
    query = (
        "SELECT binder_no, marine_ref, country_code, rate_pct, broker_ref, lien_flag "
        "FROM qnm.marine_binder WHERE net_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_binder_period: %d rows', len(frame))
    return frame


def load_marine_binder_delta(conn, expiry_date: date) -> pd.DataFrame:
    """Read the marine binder rows for one expiry date and tidy the column types."""
    query = (
        "SELECT binder_no, marine_ref, country_code, rate_pct, broker_ref, lien_flag "
        "FROM qnm.marine_binder WHERE expiry_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_binder_delta: %d rows', len(frame))
    return frame


def load_marine_binder_daily_2(conn, binder_no: str) -> pd.DataFrame:
    """Read the marine binder rows for one binder no and tidy the column types."""
    query = (
        "SELECT binder_no, marine_ref, country_code, rate_pct, broker_ref, lien_flag "
        "FROM qnm.marine_binder WHERE binder_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(binder_no,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_binder_daily_2: %d rows', len(frame))
    return frame


def load_marine_binder_delta_2(conn, remarks: str) -> pd.DataFrame:
    """Read the marine binder rows for one remarks and tidy the column types."""
    query = (
        "SELECT binder_no, marine_ref, country_code, rate_pct, broker_ref, lien_flag "
        "FROM qnm.marine_binder WHERE remarks = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_binder_delta_2: %d rows', len(frame))
    return frame


def load_marine_binder_period_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the marine binder rows for one effective date and tidy the column types."""
    query = (
        "SELECT binder_no, marine_ref, country_code, rate_pct, broker_ref, lien_flag "
        "FROM qnm.marine_binder WHERE effective_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_binder_period_2: %d rows', len(frame))
    return frame


