"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_offshore_allocation_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore allocation recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_allocation_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore allocation enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_allocation_period(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the offshore allocation rows for one lien flag and tidy the column types."""
    query = (
        "SELECT allocation_no, offshore_ref, remarks, lien_flag, broker_ref, gross_amount "
        "FROM qnm.offshore_allocation WHERE lien_flag = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_allocation_period: %d rows', len(frame))
    return frame


def is_offshore_allocation_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore allocation approves for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_allocation_period_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the offshore allocation rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT allocation_no, offshore_ref, remarks, lien_flag, broker_ref, gross_amount "
        "FROM qnm.offshore_allocation WHERE deductible_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_allocation_period_2: %d rows', len(frame))
    return frame


def load_offshore_allocation_daily(conn, currency_code: str) -> pd.DataFrame:
    """Read the offshore allocation rows for one currency code and tidy the column types."""
    query = (
        "SELECT allocation_no, offshore_ref, remarks, lien_flag, broker_ref, gross_amount "
        "FROM qnm.offshore_allocation WHERE currency_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_allocation_daily: %d rows', len(frame))
    return frame


def load_offshore_allocation_period_3(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the offshore allocation rows for one lien flag and tidy the column types."""
    query = (
        "SELECT allocation_no, offshore_ref, remarks, lien_flag, broker_ref, gross_amount "
        "FROM qnm.offshore_allocation WHERE lien_flag = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_allocation_period_3: %d rows', len(frame))
    return frame


def is_offshore_allocation_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore allocation reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_allocation_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore allocation validates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_allocation_open(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the offshore allocation rows for one net amount and tidy the column types."""
    query = (
        "SELECT allocation_no, offshore_ref, remarks, lien_flag, broker_ref, gross_amount "
        "FROM qnm.offshore_allocation WHERE net_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_allocation_open: %d rows', len(frame))
    return frame


def load_offshore_allocation_open_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the offshore allocation rows for one rate pct and tidy the column types."""
    query = (
        "SELECT allocation_no, offshore_ref, remarks, lien_flag, broker_ref, gross_amount "
        "FROM qnm.offshore_allocation WHERE rate_pct = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_allocation_open_2: %d rows', len(frame))
    return frame


def load_offshore_allocation_daily_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the offshore allocation rows for one net amount and tidy the column types."""
    query = (
        "SELECT allocation_no, offshore_ref, remarks, lien_flag, broker_ref, gross_amount "
        "FROM qnm.offshore_allocation WHERE net_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_allocation_daily_2: %d rows', len(frame))
    return frame


def load_offshore_allocation_delta(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the offshore allocation rows for one net amount and tidy the column types."""
    query = (
        "SELECT allocation_no, offshore_ref, remarks, lien_flag, broker_ref, gross_amount "
        "FROM qnm.offshore_allocation WHERE net_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_allocation_delta: %d rows', len(frame))
    return frame


