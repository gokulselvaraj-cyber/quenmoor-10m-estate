"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_cancellation_daily(conn, broker_ref: str) -> pd.DataFrame:
    """Read the fleet cancellation rows for one broker ref and tidy the column types."""
    query = (
        "SELECT cancellation_no, fleet_ref, status_code, tax_amount, broker_ref, net_amount "
        "FROM qnm.fleet_cancellation WHERE broker_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_fleet_cancellation_daily: %d rows', len(frame))
    return frame


def load_fleet_cancellation_delta(conn, currency_code: str) -> pd.DataFrame:
    """Read the fleet cancellation rows for one currency code and tidy the column types."""
    query = (
        "SELECT cancellation_no, fleet_ref, status_code, tax_amount, broker_ref, net_amount "
        "FROM qnm.fleet_cancellation WHERE currency_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_fleet_cancellation_delta: %d rows', len(frame))
    return frame


def load_fleet_cancellation_period(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the fleet cancellation rows for one net amount and tidy the column types."""
    query = (
        "SELECT cancellation_no, fleet_ref, status_code, tax_amount, broker_ref, net_amount "
        "FROM qnm.fleet_cancellation WHERE net_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_fleet_cancellation_period: %d rows', len(frame))
    return frame


def is_fleet_cancellation_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet cancellation archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_cancellation_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet cancellation allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_cancellation_period_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the fleet cancellation rows for one cargo class and tidy the column types."""
    query = (
        "SELECT cancellation_no, fleet_ref, status_code, tax_amount, broker_ref, net_amount "
        "FROM qnm.fleet_cancellation WHERE cargo_class = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_fleet_cancellation_period_2: %d rows', len(frame))
    return frame


def is_fleet_cancellation_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet cancellation flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


