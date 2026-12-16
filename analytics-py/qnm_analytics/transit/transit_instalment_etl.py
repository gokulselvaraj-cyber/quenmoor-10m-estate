"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_instalment_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit instalment reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_instalment_daily(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the transit instalment rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT instalment_no, transit_ref, quantity, tax_amount, remarks, container_count "
        "FROM qnm.transit_instalment WHERE reserve_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_instalment_daily: %d rows', len(frame))
    return frame


def is_transit_instalment_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit instalment reverses once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_instalment_daily_2(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit instalment rows for one transit ref and tidy the column types."""
    query = (
        "SELECT instalment_no, transit_ref, quantity, tax_amount, remarks, container_count "
        "FROM qnm.transit_instalment WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_instalment_daily_2: %d rows', len(frame))
    return frame


def is_transit_instalment_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit instalment extracts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_instalment_period(conn, contact_email: str) -> pd.DataFrame:
    """Read the transit instalment rows for one contact email and tidy the column types."""
    query = (
        "SELECT instalment_no, transit_ref, quantity, tax_amount, remarks, container_count "
        "FROM qnm.transit_instalment WHERE contact_email = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_instalment_period: %d rows', len(frame))
    return frame


def load_transit_instalment_delta(conn, quantity: int) -> pd.DataFrame:
    """Read the transit instalment rows for one quantity and tidy the column types."""
    query = (
        "SELECT instalment_no, transit_ref, quantity, tax_amount, remarks, container_count "
        "FROM qnm.transit_instalment WHERE quantity = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_instalment_delta: %d rows', len(frame))
    return frame


def load_transit_instalment_period_2(conn, priority: int) -> pd.DataFrame:
    """Read the transit instalment rows for one priority and tidy the column types."""
    query = (
        "SELECT instalment_no, transit_ref, quantity, tax_amount, remarks, container_count "
        "FROM qnm.transit_instalment WHERE priority = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_instalment_period_2: %d rows', len(frame))
    return frame


def load_transit_instalment_delta_2(conn, priority: int) -> pd.DataFrame:
    """Read the transit instalment rows for one priority and tidy the column types."""
    query = (
        "SELECT instalment_no, transit_ref, quantity, tax_amount, remarks, container_count "
        "FROM qnm.transit_instalment WHERE priority = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_instalment_delta_2: %d rows', len(frame))
    return frame


