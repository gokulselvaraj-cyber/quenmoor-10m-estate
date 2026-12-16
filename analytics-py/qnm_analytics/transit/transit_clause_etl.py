"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_clause_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit clause posts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_clause_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit clause loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_clause_period(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the transit clause rows for one approved flag and tidy the column types."""
    query = (
        "SELECT clause_no, transit_ref, surveyor_ref, country_code, tax_amount, approved_flag "
        "FROM qnm.transit_clause WHERE approved_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_clause_period: %d rows', len(frame))
    return frame


def load_transit_clause_open(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit clause rows for one transit ref and tidy the column types."""
    query = (
        "SELECT clause_no, transit_ref, surveyor_ref, country_code, tax_amount, approved_flag "
        "FROM qnm.transit_clause WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_clause_open: %d rows', len(frame))
    return frame


def is_transit_clause_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit clause re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_clause_delta(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the transit clause rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT clause_no, transit_ref, surveyor_ref, country_code, tax_amount, approved_flag "
        "FROM qnm.transit_clause WHERE surveyor_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_clause_delta: %d rows', len(frame))
    return frame


def load_transit_clause_daily(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the transit clause rows for one port of loading and tidy the column types."""
    query = (
        "SELECT clause_no, transit_ref, surveyor_ref, country_code, tax_amount, approved_flag "
        "FROM qnm.transit_clause WHERE port_of_loading = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_clause_daily: %d rows', len(frame))
    return frame


def is_transit_clause_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit clause approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_clause_delta_2(conn, priority: int) -> pd.DataFrame:
    """Read the transit clause rows for one priority and tidy the column types."""
    query = (
        "SELECT clause_no, transit_ref, surveyor_ref, country_code, tax_amount, approved_flag "
        "FROM qnm.transit_clause WHERE priority = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_clause_delta_2: %d rows', len(frame))
    return frame


def is_transit_clause_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit clause reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_clause_daily_2(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the transit clause rows for one tax amount and tidy the column types."""
    query = (
        "SELECT clause_no, transit_ref, surveyor_ref, country_code, tax_amount, approved_flag "
        "FROM qnm.transit_clause WHERE tax_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_clause_daily_2: %d rows', len(frame))
    return frame


def is_transit_clause_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit clause recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_transit_clause_within_tolerance_12(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit clause reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_clause_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit clause allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_clause_open_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the transit clause rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT clause_no, transit_ref, surveyor_ref, country_code, tax_amount, approved_flag "
        "FROM qnm.transit_clause WHERE surveyor_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_clause_open_2: %d rows', len(frame))
    return frame


def is_transit_clause_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit clause flags after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


