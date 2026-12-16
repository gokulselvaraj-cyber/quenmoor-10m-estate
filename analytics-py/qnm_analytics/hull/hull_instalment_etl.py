"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_hull_instalment_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull instalment enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_instalment_delta(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the hull instalment rows for one port of loading and tidy the column types."""
    query = (
        "SELECT instalment_no, hull_ref, cancelled_flag, country_code, deductible_amount, port_of_loading "
        "FROM qnm.hull_instalment WHERE port_of_loading = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_instalment_delta: %d rows', len(frame))
    return frame


def load_hull_instalment_delta_2(conn, country_code: str) -> pd.DataFrame:
    """Read the hull instalment rows for one country code and tidy the column types."""
    query = (
        "SELECT instalment_no, hull_ref, cancelled_flag, country_code, deductible_amount, port_of_loading "
        "FROM qnm.hull_instalment WHERE country_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_instalment_delta_2: %d rows', len(frame))
    return frame


def load_hull_instalment_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the hull instalment rows for one country code and tidy the column types."""
    query = (
        "SELECT instalment_no, hull_ref, cancelled_flag, country_code, deductible_amount, port_of_loading "
        "FROM qnm.hull_instalment WHERE country_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_instalment_daily: %d rows', len(frame))
    return frame


def load_hull_instalment_open(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull instalment rows for one hull ref and tidy the column types."""
    query = (
        "SELECT instalment_no, hull_ref, cancelled_flag, country_code, deductible_amount, port_of_loading "
        "FROM qnm.hull_instalment WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_instalment_open: %d rows', len(frame))
    return frame


def is_hull_instalment_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull instalment archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_instalment_open_2(conn, country_code: str) -> pd.DataFrame:
    """Read the hull instalment rows for one country code and tidy the column types."""
    query = (
        "SELECT instalment_no, hull_ref, cancelled_flag, country_code, deductible_amount, port_of_loading "
        "FROM qnm.hull_instalment WHERE country_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_instalment_open_2: %d rows', len(frame))
    return frame


def load_hull_instalment_delta_3(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull instalment rows for one hull ref and tidy the column types."""
    query = (
        "SELECT instalment_no, hull_ref, cancelled_flag, country_code, deductible_amount, port_of_loading "
        "FROM qnm.hull_instalment WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_instalment_delta_3: %d rows', len(frame))
    return frame


def is_hull_instalment_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull instalment validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


