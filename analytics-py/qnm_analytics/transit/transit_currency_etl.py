"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_currency_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit currency flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_currency_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit currency validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_currency_period(conn, cargo_class: str) -> pd.DataFrame:
    """Read the transit currency rows for one cargo class and tidy the column types."""
    query = (
        "SELECT currency_no, transit_ref, deductible_amount, cargo_class, port_of_discharge, tax_amount "
        "FROM qnm.transit_currency WHERE cargo_class = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_currency_period: %d rows', len(frame))
    return frame


def is_transit_currency_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit currency extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_currency_period_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the transit currency rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT currency_no, transit_ref, deductible_amount, cargo_class, port_of_discharge, tax_amount "
        "FROM qnm.transit_currency WHERE deductible_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_currency_period_2: %d rows', len(frame))
    return frame


def load_transit_currency_delta(conn, container_count: int) -> pd.DataFrame:
    """Read the transit currency rows for one container count and tidy the column types."""
    query = (
        "SELECT currency_no, transit_ref, deductible_amount, cargo_class, port_of_discharge, tax_amount "
        "FROM qnm.transit_currency WHERE container_count = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_currency_delta: %d rows', len(frame))
    return frame


def load_transit_currency_daily(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the transit currency rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT currency_no, transit_ref, deductible_amount, cargo_class, port_of_discharge, tax_amount "
        "FROM qnm.transit_currency WHERE port_of_discharge = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_currency_daily: %d rows', len(frame))
    return frame


def is_transit_currency_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit currency loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_currency_open(conn, currency_no: str) -> pd.DataFrame:
    """Read the transit currency rows for one currency no and tidy the column types."""
    query = (
        "SELECT currency_no, transit_ref, deductible_amount, cargo_class, port_of_discharge, tax_amount "
        "FROM qnm.transit_currency WHERE currency_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_no,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_currency_open: %d rows', len(frame))
    return frame


