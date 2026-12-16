"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_voyage_delta(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore voyage rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT voyage_no, offshore_ref, country_code, gross_amount, remarks, net_amount "
        "FROM qnm.offshore_voyage WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_offshore_voyage_delta: %d rows', len(frame))
    return frame


def is_offshore_voyage_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore voyage recalculates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_voyage_daily(conn, voyage_no: str) -> pd.DataFrame:
    """Read the offshore voyage rows for one voyage no and tidy the column types."""
    query = (
        "SELECT voyage_no, offshore_ref, country_code, gross_amount, remarks, net_amount "
        "FROM qnm.offshore_voyage WHERE voyage_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_offshore_voyage_daily: %d rows', len(frame))
    return frame


def is_offshore_voyage_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore voyage posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_voyage_daily_2(conn, country_code: str) -> pd.DataFrame:
    """Read the offshore voyage rows for one country code and tidy the column types."""
    query = (
        "SELECT voyage_no, offshore_ref, country_code, gross_amount, remarks, net_amount "
        "FROM qnm.offshore_voyage WHERE country_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_offshore_voyage_daily_2: %d rows', len(frame))
    return frame


def load_offshore_voyage_period(conn, voyage_no: str) -> pd.DataFrame:
    """Read the offshore voyage rows for one voyage no and tidy the column types."""
    query = (
        "SELECT voyage_no, offshore_ref, country_code, gross_amount, remarks, net_amount "
        "FROM qnm.offshore_voyage WHERE voyage_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_offshore_voyage_period: %d rows', len(frame))
    return frame


def load_offshore_voyage_period_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the offshore voyage rows for one gross amount and tidy the column types."""
    query = (
        "SELECT voyage_no, offshore_ref, country_code, gross_amount, remarks, net_amount "
        "FROM qnm.offshore_voyage WHERE gross_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_offshore_voyage_period_2: %d rows', len(frame))
    return frame


def is_offshore_voyage_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore voyage reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_voyage_delta_2(conn, remarks: str) -> pd.DataFrame:
    """Read the offshore voyage rows for one remarks and tidy the column types."""
    query = (
        "SELECT voyage_no, offshore_ref, country_code, gross_amount, remarks, net_amount "
        "FROM qnm.offshore_voyage WHERE remarks = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_offshore_voyage_delta_2: %d rows', len(frame))
    return frame


