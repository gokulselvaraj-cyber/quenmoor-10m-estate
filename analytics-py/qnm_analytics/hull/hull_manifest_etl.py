"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_manifest_daily(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the hull manifest rows for one gross amount and tidy the column types."""
    query = (
        "SELECT manifest_no, hull_ref, status_code, tax_amount, quantity, gross_amount "
        "FROM qnm.hull_manifest WHERE gross_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_manifest_daily: %d rows', len(frame))
    return frame


def load_hull_manifest_daily_2(conn, manifest_no: str) -> pd.DataFrame:
    """Read the hull manifest rows for one manifest no and tidy the column types."""
    query = (
        "SELECT manifest_no, hull_ref, status_code, tax_amount, quantity, gross_amount "
        "FROM qnm.hull_manifest WHERE manifest_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(manifest_no,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_manifest_daily_2: %d rows', len(frame))
    return frame


def load_hull_manifest_daily_3(conn, quantity: int) -> pd.DataFrame:
    """Read the hull manifest rows for one quantity and tidy the column types."""
    query = (
        "SELECT manifest_no, hull_ref, status_code, tax_amount, quantity, gross_amount "
        "FROM qnm.hull_manifest WHERE quantity = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_manifest_daily_3: %d rows', len(frame))
    return frame


def load_hull_manifest_delta(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the hull manifest rows for one gross amount and tidy the column types."""
    query = (
        "SELECT manifest_no, hull_ref, status_code, tax_amount, quantity, gross_amount "
        "FROM qnm.hull_manifest WHERE gross_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_manifest_delta: %d rows', len(frame))
    return frame


def load_hull_manifest_daily_4(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the hull manifest rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT manifest_no, hull_ref, status_code, tax_amount, quantity, gross_amount "
        "FROM qnm.hull_manifest WHERE cancelled_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_manifest_daily_4: %d rows', len(frame))
    return frame


def is_hull_manifest_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull manifest flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_manifest_open(conn, insured_name: str) -> pd.DataFrame:
    """Read the hull manifest rows for one insured name and tidy the column types."""
    query = (
        "SELECT manifest_no, hull_ref, status_code, tax_amount, quantity, gross_amount "
        "FROM qnm.hull_manifest WHERE insured_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_manifest_open: %d rows', len(frame))
    return frame


def load_hull_manifest_period(conn, quantity: int) -> pd.DataFrame:
    """Read the hull manifest rows for one quantity and tidy the column types."""
    query = (
        "SELECT manifest_no, hull_ref, status_code, tax_amount, quantity, gross_amount "
        "FROM qnm.hull_manifest WHERE quantity = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_manifest_period: %d rows', len(frame))
    return frame


def load_hull_manifest_delta_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the hull manifest rows for one insured name and tidy the column types."""
    query = (
        "SELECT manifest_no, hull_ref, status_code, tax_amount, quantity, gross_amount "
        "FROM qnm.hull_manifest WHERE insured_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_hull_manifest_delta_2: %d rows', len(frame))
    return frame


