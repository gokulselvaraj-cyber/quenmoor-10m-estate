"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_accumulation_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit accumulation extracts when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_accumulation_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit accumulation reports on for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_accumulation_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit accumulation recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_accumulation_open(conn, country_code: str) -> pd.DataFrame:
    """Read the transit accumulation rows for one country code and tidy the column types."""
    query = (
        "SELECT accumulation_no, transit_ref, line_count, broker_ref, country_code, reserve_amount "
        "FROM qnm.transit_accumulation WHERE country_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_accumulation_open: %d rows', len(frame))
    return frame


def is_transit_accumulation_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit accumulation reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_accumulation_period(conn, line_count: int) -> pd.DataFrame:
    """Read the transit accumulation rows for one line count and tidy the column types."""
    query = (
        "SELECT accumulation_no, transit_ref, line_count, broker_ref, country_code, reserve_amount "
        "FROM qnm.transit_accumulation WHERE line_count = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_accumulation_period: %d rows', len(frame))
    return frame


def is_transit_accumulation_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit accumulation validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_accumulation_delta(conn, line_count: int) -> pd.DataFrame:
    """Read the transit accumulation rows for one line count and tidy the column types."""
    query = (
        "SELECT accumulation_no, transit_ref, line_count, broker_ref, country_code, reserve_amount "
        "FROM qnm.transit_accumulation WHERE line_count = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_accumulation_delta: %d rows', len(frame))
    return frame


