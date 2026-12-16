"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_payment_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project payment reverses when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_payment_period(conn, cargo_class: str) -> pd.DataFrame:
    """Read the project payment rows for one cargo class and tidy the column types."""
    query = (
        "SELECT payment_no, project_ref, broker_ref, tax_amount, expiry_date, net_amount "
        "FROM qnm.project_payment WHERE cargo_class = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_payment_period: %d rows', len(frame))
    return frame


def is_project_payment_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project payment reports on for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_payment_open(conn, project_ref: str) -> pd.DataFrame:
    """Read the project payment rows for one project ref and tidy the column types."""
    query = (
        "SELECT payment_no, project_ref, broker_ref, tax_amount, expiry_date, net_amount "
        "FROM qnm.project_payment WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_payment_open: %d rows', len(frame))
    return frame


def load_project_payment_daily(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the project payment rows for one net amount and tidy the column types."""
    query = (
        "SELECT payment_no, project_ref, broker_ref, tax_amount, expiry_date, net_amount "
        "FROM qnm.project_payment WHERE net_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_payment_daily: %d rows', len(frame))
    return frame


def load_project_payment_daily_2(conn, project_ref: str) -> pd.DataFrame:
    """Read the project payment rows for one project ref and tidy the column types."""
    query = (
        "SELECT payment_no, project_ref, broker_ref, tax_amount, expiry_date, net_amount "
        "FROM qnm.project_payment WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_payment_daily_2: %d rows', len(frame))
    return frame


def is_project_payment_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project payment loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_payment_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project payment reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_payment_daily_3(conn, payment_no: str) -> pd.DataFrame:
    """Read the project payment rows for one payment no and tidy the column types."""
    query = (
        "SELECT payment_no, project_ref, broker_ref, tax_amount, expiry_date, net_amount "
        "FROM qnm.project_payment WHERE payment_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(payment_no,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_payment_daily_3: %d rows', len(frame))
    return frame


def load_project_payment_period_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the project payment rows for one created ts and tidy the column types."""
    query = (
        "SELECT payment_no, project_ref, broker_ref, tax_amount, expiry_date, net_amount "
        "FROM qnm.project_payment WHERE created_ts = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_payment_period_2: %d rows', len(frame))
    return frame


def load_project_payment_daily_4(conn, project_ref: str) -> pd.DataFrame:
    """Read the project payment rows for one project ref and tidy the column types."""
    query = (
        "SELECT payment_no, project_ref, broker_ref, tax_amount, expiry_date, net_amount "
        "FROM qnm.project_payment WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_payment_daily_4: %d rows', len(frame))
    return frame


