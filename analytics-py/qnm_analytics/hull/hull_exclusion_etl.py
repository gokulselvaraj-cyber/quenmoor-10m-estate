"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_hull_exclusion_within_tolerance(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull exclusion re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_exclusion_open(conn, country_code: str) -> pd.DataFrame:
    """Read the hull exclusion rows for one country code and tidy the column types."""
    query = (
        "SELECT exclusion_no, hull_ref, effective_date, lien_flag, tax_amount, created_by "
        "FROM qnm.hull_exclusion WHERE country_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_hull_exclusion_open: %d rows', len(frame))
    return frame


def load_hull_exclusion_period(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull exclusion rows for one hull ref and tidy the column types."""
    query = (
        "SELECT exclusion_no, hull_ref, effective_date, lien_flag, tax_amount, created_by "
        "FROM qnm.hull_exclusion WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_hull_exclusion_period: %d rows', len(frame))
    return frame


def load_hull_exclusion_open_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the hull exclusion rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT exclusion_no, hull_ref, effective_date, lien_flag, tax_amount, created_by "
        "FROM qnm.hull_exclusion WHERE voyage_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_hull_exclusion_open_2: %d rows', len(frame))
    return frame


def load_hull_exclusion_period_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the hull exclusion rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT exclusion_no, hull_ref, effective_date, lien_flag, tax_amount, created_by "
        "FROM qnm.hull_exclusion WHERE voyage_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_hull_exclusion_period_2: %d rows', len(frame))
    return frame


def load_hull_exclusion_open_3(conn, exclusion_no: str) -> pd.DataFrame:
    """Read the hull exclusion rows for one exclusion no and tidy the column types."""
    query = (
        "SELECT exclusion_no, hull_ref, effective_date, lien_flag, tax_amount, created_by "
        "FROM qnm.hull_exclusion WHERE exclusion_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(exclusion_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_hull_exclusion_open_3: %d rows', len(frame))
    return frame


def load_hull_exclusion_open_4(conn, created_by: str) -> pd.DataFrame:
    """Read the hull exclusion rows for one created by and tidy the column types."""
    query = (
        "SELECT exclusion_no, hull_ref, effective_date, lien_flag, tax_amount, created_by "
        "FROM qnm.hull_exclusion WHERE created_by = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_hull_exclusion_open_4: %d rows', len(frame))
    return frame


def is_hull_exclusion_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull exclusion validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_exclusion_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull exclusion loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_exclusion_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the hull exclusion rows for one country code and tidy the column types."""
    query = (
        "SELECT exclusion_no, hull_ref, effective_date, lien_flag, tax_amount, created_by "
        "FROM qnm.hull_exclusion WHERE country_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_hull_exclusion_daily: %d rows', len(frame))
    return frame


