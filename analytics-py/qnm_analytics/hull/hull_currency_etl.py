"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_currency_daily(conn, effective_date: date) -> pd.DataFrame:
    """Read the hull currency rows for one effective date and tidy the column types."""
    query = (
        "SELECT currency_no, hull_ref, gross_amount, effective_date, voyage_ref, expiry_date "
        "FROM qnm.hull_currency WHERE effective_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_currency_daily: %d rows', len(frame))
    return frame


def is_hull_currency_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull currency validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_currency_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull currency archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_currency_open(conn, quantity: int) -> pd.DataFrame:
    """Read the hull currency rows for one quantity and tidy the column types."""
    query = (
        "SELECT currency_no, hull_ref, gross_amount, effective_date, voyage_ref, expiry_date "
        "FROM qnm.hull_currency WHERE quantity = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_currency_open: %d rows', len(frame))
    return frame


def load_hull_currency_delta(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the hull currency rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT currency_no, hull_ref, gross_amount, effective_date, voyage_ref, expiry_date "
        "FROM qnm.hull_currency WHERE voyage_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_currency_delta: %d rows', len(frame))
    return frame


def load_hull_currency_period(conn, effective_date: date) -> pd.DataFrame:
    """Read the hull currency rows for one effective date and tidy the column types."""
    query = (
        "SELECT currency_no, hull_ref, gross_amount, effective_date, voyage_ref, expiry_date "
        "FROM qnm.hull_currency WHERE effective_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_currency_period: %d rows', len(frame))
    return frame


def is_hull_currency_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull currency validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_currency_open_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the hull currency rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT currency_no, hull_ref, gross_amount, effective_date, voyage_ref, expiry_date "
        "FROM qnm.hull_currency WHERE gross_weight_kg = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_currency_open_2: %d rows', len(frame))
    return frame


def load_hull_currency_open_3(conn, vessel_name: str) -> pd.DataFrame:
    """Read the hull currency rows for one vessel name and tidy the column types."""
    query = (
        "SELECT currency_no, hull_ref, gross_amount, effective_date, voyage_ref, expiry_date "
        "FROM qnm.hull_currency WHERE vessel_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_currency_open_3: %d rows', len(frame))
    return frame


def is_hull_currency_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull currency loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_currency_open_4(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the hull currency rows for one gross amount and tidy the column types."""
    query = (
        "SELECT currency_no, hull_ref, gross_amount, effective_date, voyage_ref, expiry_date "
        "FROM qnm.hull_currency WHERE gross_amount = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_currency_open_4: %d rows', len(frame))
    return frame


def is_hull_currency_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull currency extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


