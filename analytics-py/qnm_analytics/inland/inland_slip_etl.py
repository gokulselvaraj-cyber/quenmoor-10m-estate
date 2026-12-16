"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_slip_period(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the inland slip rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT slip_no, inland_ref, tax_amount, net_amount, cargo_class, port_of_discharge "
        "FROM qnm.inland_slip WHERE port_of_discharge = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_slip_period: %d rows', len(frame))
    return frame


def is_inland_slip_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland slip allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_slip_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland slip validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_slip_daily(conn, contact_email: str) -> pd.DataFrame:
    """Read the inland slip rows for one contact email and tidy the column types."""
    query = (
        "SELECT slip_no, inland_ref, tax_amount, net_amount, cargo_class, port_of_discharge "
        "FROM qnm.inland_slip WHERE contact_email = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_slip_daily: %d rows', len(frame))
    return frame


def load_inland_slip_period_2(conn, country_code: str) -> pd.DataFrame:
    """Read the inland slip rows for one country code and tidy the column types."""
    query = (
        "SELECT slip_no, inland_ref, tax_amount, net_amount, cargo_class, port_of_discharge "
        "FROM qnm.inland_slip WHERE country_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_slip_period_2: %d rows', len(frame))
    return frame


def is_inland_slip_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland slip re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_slip_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland slip approves for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_slip_period_3(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the inland slip rows for one net amount and tidy the column types."""
    query = (
        "SELECT slip_no, inland_ref, tax_amount, net_amount, cargo_class, port_of_discharge "
        "FROM qnm.inland_slip WHERE net_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_slip_period_3: %d rows', len(frame))
    return frame


def load_inland_slip_delta(conn, cargo_class: str) -> pd.DataFrame:
    """Read the inland slip rows for one cargo class and tidy the column types."""
    query = (
        "SELECT slip_no, inland_ref, tax_amount, net_amount, cargo_class, port_of_discharge "
        "FROM qnm.inland_slip WHERE cargo_class = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_slip_delta: %d rows', len(frame))
    return frame


def load_inland_slip_daily_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the inland slip rows for one net amount and tidy the column types."""
    query = (
        "SELECT slip_no, inland_ref, tax_amount, net_amount, cargo_class, port_of_discharge "
        "FROM qnm.inland_slip WHERE net_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_inland_slip_daily_2: %d rows', len(frame))
    return frame


