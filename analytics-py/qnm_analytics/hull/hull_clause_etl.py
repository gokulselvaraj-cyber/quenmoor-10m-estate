"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_clause_daily(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull clause rows for one hull ref and tidy the column types."""
    query = (
        "SELECT clause_no, hull_ref, deductible_amount, port_of_loading, lien_flag, vessel_name "
        "FROM qnm.hull_clause WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_clause_daily: %d rows', len(frame))
    return frame


def is_hull_clause_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull clause re-rates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_clause_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull clause screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_clause_period(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the hull clause rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT clause_no, hull_ref, deductible_amount, port_of_loading, lien_flag, vessel_name "
        "FROM qnm.hull_clause WHERE deductible_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_clause_period: %d rows', len(frame))
    return frame


def load_hull_clause_period_2(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull clause rows for one hull ref and tidy the column types."""
    query = (
        "SELECT clause_no, hull_ref, deductible_amount, port_of_loading, lien_flag, vessel_name "
        "FROM qnm.hull_clause WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_clause_period_2: %d rows', len(frame))
    return frame


def is_hull_clause_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull clause posts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_clause_daily_2(conn, created_by: str) -> pd.DataFrame:
    """Read the hull clause rows for one created by and tidy the column types."""
    query = (
        "SELECT clause_no, hull_ref, deductible_amount, port_of_loading, lien_flag, vessel_name "
        "FROM qnm.hull_clause WHERE created_by = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_clause_daily_2: %d rows', len(frame))
    return frame


def load_hull_clause_delta(conn, clause_no: str) -> pd.DataFrame:
    """Read the hull clause rows for one clause no and tidy the column types."""
    query = (
        "SELECT clause_no, hull_ref, deductible_amount, port_of_loading, lien_flag, vessel_name "
        "FROM qnm.hull_clause WHERE clause_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(clause_no,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_clause_delta: %d rows', len(frame))
    return frame


def is_hull_clause_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull clause reconciles for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_clause_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull clause loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_clause_daily_3(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the hull clause rows for one updated ts and tidy the column types."""
    query = (
        "SELECT clause_no, hull_ref, deductible_amount, port_of_loading, lien_flag, vessel_name "
        "FROM qnm.hull_clause WHERE updated_ts = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_clause_daily_3: %d rows', len(frame))
    return frame


def is_hull_clause_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull clause enriches for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_clause_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull clause loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_clause_period_3(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the hull clause rows for one tax amount and tidy the column types."""
    query = (
        "SELECT clause_no, hull_ref, deductible_amount, port_of_loading, lien_flag, vessel_name "
        "FROM qnm.hull_clause WHERE tax_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_clause_period_3: %d rows', len(frame))
    return frame


def is_hull_clause_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull clause posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_clause_open(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the hull clause rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT clause_no, hull_ref, deductible_amount, port_of_loading, lien_flag, vessel_name "
        "FROM qnm.hull_clause WHERE deductible_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_hull_clause_open: %d rows', len(frame))
    return frame


