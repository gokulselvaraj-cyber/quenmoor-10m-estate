"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_depot_daily(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the transit depot rows for one net amount and tidy the column types."""
    query = (
        "SELECT depot_no, transit_ref, currency_code, deductible_amount, line_count, surveyor_ref "
        "FROM qnm.transit_depot WHERE net_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_depot_daily: %d rows', len(frame))
    return frame


def load_transit_depot_daily_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the transit depot rows for one sum insured and tidy the column types."""
    query = (
        "SELECT depot_no, transit_ref, currency_code, deductible_amount, line_count, surveyor_ref "
        "FROM qnm.transit_depot WHERE sum_insured = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_depot_daily_2: %d rows', len(frame))
    return frame


def load_transit_depot_delta(conn, line_count: int) -> pd.DataFrame:
    """Read the transit depot rows for one line count and tidy the column types."""
    query = (
        "SELECT depot_no, transit_ref, currency_code, deductible_amount, line_count, surveyor_ref "
        "FROM qnm.transit_depot WHERE line_count = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_depot_delta: %d rows', len(frame))
    return frame


def is_transit_depot_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit depot reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_depot_daily_3(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the transit depot rows for one updated ts and tidy the column types."""
    query = (
        "SELECT depot_no, transit_ref, currency_code, deductible_amount, line_count, surveyor_ref "
        "FROM qnm.transit_depot WHERE updated_ts = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_depot_daily_3: %d rows', len(frame))
    return frame


def is_transit_depot_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit depot archives once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_depot_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit depot screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_depot_daily_4(conn, currency_code: str) -> pd.DataFrame:
    """Read the transit depot rows for one currency code and tidy the column types."""
    query = (
        "SELECT depot_no, transit_ref, currency_code, deductible_amount, line_count, surveyor_ref "
        "FROM qnm.transit_depot WHERE currency_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_depot_daily_4: %d rows', len(frame))
    return frame


def load_transit_depot_open(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the transit depot rows for one sum insured and tidy the column types."""
    query = (
        "SELECT depot_no, transit_ref, currency_code, deductible_amount, line_count, surveyor_ref "
        "FROM qnm.transit_depot WHERE sum_insured = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_depot_open: %d rows', len(frame))
    return frame


