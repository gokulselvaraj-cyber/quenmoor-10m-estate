"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_payment_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability payment reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_payment_daily(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the liability payment rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT payment_no, liability_ref, treaty_ref, container_count, voyage_ref, reserve_amount "
        "FROM qnm.liability_payment WHERE voyage_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_payment_daily: %d rows', len(frame))
    return frame


def load_liability_payment_delta(conn, container_count: int) -> pd.DataFrame:
    """Read the liability payment rows for one container count and tidy the column types."""
    query = (
        "SELECT payment_no, liability_ref, treaty_ref, container_count, voyage_ref, reserve_amount "
        "FROM qnm.liability_payment WHERE container_count = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_payment_delta: %d rows', len(frame))
    return frame


def load_liability_payment_daily_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the liability payment rows for one peril code and tidy the column types."""
    query = (
        "SELECT payment_no, liability_ref, treaty_ref, container_count, voyage_ref, reserve_amount "
        "FROM qnm.liability_payment WHERE peril_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_payment_daily_2: %d rows', len(frame))
    return frame


def is_liability_payment_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability payment reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_payment_period(conn, container_count: int) -> pd.DataFrame:
    """Read the liability payment rows for one container count and tidy the column types."""
    query = (
        "SELECT payment_no, liability_ref, treaty_ref, container_count, voyage_ref, reserve_amount "
        "FROM qnm.liability_payment WHERE container_count = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_payment_period: %d rows', len(frame))
    return frame


def load_liability_payment_delta_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the liability payment rows for one lien flag and tidy the column types."""
    query = (
        "SELECT payment_no, liability_ref, treaty_ref, container_count, voyage_ref, reserve_amount "
        "FROM qnm.liability_payment WHERE lien_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_payment_delta_2: %d rows', len(frame))
    return frame


def is_liability_payment_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability payment loads for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


