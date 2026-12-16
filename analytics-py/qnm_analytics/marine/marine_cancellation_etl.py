"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_cancellation_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine cancellation enriches so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_cancellation_open(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the marine cancellation rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT cancellation_no, marine_ref, insured_name, approved_flag, voyage_ref, cargo_class "
        "FROM qnm.marine_cancellation WHERE voyage_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_marine_cancellation_open: %d rows', len(frame))
    return frame


def load_marine_cancellation_delta(conn, cargo_class: str) -> pd.DataFrame:
    """Read the marine cancellation rows for one cargo class and tidy the column types."""
    query = (
        "SELECT cancellation_no, marine_ref, insured_name, approved_flag, voyage_ref, cargo_class "
        "FROM qnm.marine_cancellation WHERE cargo_class = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    log.info('load_marine_cancellation_delta: %d rows', len(frame))
    return frame


def load_marine_cancellation_delta_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the marine cancellation rows for one insured name and tidy the column types."""
    query = (
        "SELECT cancellation_no, marine_ref, insured_name, approved_flag, voyage_ref, cargo_class "
        "FROM qnm.marine_cancellation WHERE insured_name = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_marine_cancellation_delta_2: %d rows', len(frame))
    return frame


def is_marine_cancellation_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine cancellation re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_cancellation_open_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the marine cancellation rows for one net amount and tidy the column types."""
    query = (
        "SELECT cancellation_no, marine_ref, insured_name, approved_flag, voyage_ref, cargo_class "
        "FROM qnm.marine_cancellation WHERE net_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    log.info('load_marine_cancellation_open_2: %d rows', len(frame))
    return frame


def load_marine_cancellation_daily(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine cancellation rows for one marine ref and tidy the column types."""
    query = (
        "SELECT cancellation_no, marine_ref, insured_name, approved_flag, voyage_ref, cargo_class "
        "FROM qnm.marine_cancellation WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    log.info('load_marine_cancellation_daily: %d rows', len(frame))
    return frame


def load_marine_cancellation_daily_2(conn, priority: int) -> pd.DataFrame:
    """Read the marine cancellation rows for one priority and tidy the column types."""
    query = (
        "SELECT cancellation_no, marine_ref, insured_name, approved_flag, voyage_ref, cargo_class "
        "FROM qnm.marine_cancellation WHERE priority = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_marine_cancellation_daily_2: %d rows', len(frame))
    return frame


def load_marine_cancellation_open_3(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the marine cancellation rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT cancellation_no, marine_ref, insured_name, approved_flag, voyage_ref, cargo_class "
        "FROM qnm.marine_cancellation WHERE voyage_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_marine_cancellation_open_3: %d rows', len(frame))
    return frame


def load_marine_cancellation_open_4(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the marine cancellation rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT cancellation_no, marine_ref, insured_name, approved_flag, voyage_ref, cargo_class "
        "FROM qnm.marine_cancellation WHERE treaty_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_marine_cancellation_open_4: %d rows', len(frame))
    return frame


def load_marine_cancellation_open_5(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the marine cancellation rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT cancellation_no, marine_ref, insured_name, approved_flag, voyage_ref, cargo_class "
        "FROM qnm.marine_cancellation WHERE treaty_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_marine_cancellation_open_5: %d rows', len(frame))
    return frame


def load_marine_cancellation_period(conn, priority: int) -> pd.DataFrame:
    """Read the marine cancellation rows for one priority and tidy the column types."""
    query = (
        "SELECT cancellation_no, marine_ref, insured_name, approved_flag, voyage_ref, cargo_class "
        "FROM qnm.marine_cancellation WHERE priority = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_marine_cancellation_period: %d rows', len(frame))
    return frame


def load_marine_cancellation_daily_3(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the marine cancellation rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT cancellation_no, marine_ref, insured_name, approved_flag, voyage_ref, cargo_class "
        "FROM qnm.marine_cancellation WHERE voyage_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_marine_cancellation_daily_3: %d rows', len(frame))
    return frame


