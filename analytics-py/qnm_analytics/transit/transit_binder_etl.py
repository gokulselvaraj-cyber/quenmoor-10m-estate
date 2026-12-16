"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_binder_delta(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the transit binder rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT binder_no, transit_ref, priority, gross_weight_kg, line_count, tax_amount "
        "FROM qnm.transit_binder WHERE treaty_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_binder_delta: %d rows', len(frame))
    return frame


def is_transit_binder_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit binder allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_binder_delta_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the transit binder rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT binder_no, transit_ref, priority, gross_weight_kg, line_count, tax_amount "
        "FROM qnm.transit_binder WHERE cancelled_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_binder_delta_2: %d rows', len(frame))
    return frame


def load_transit_binder_delta_3(conn, contact_email: str) -> pd.DataFrame:
    """Read the transit binder rows for one contact email and tidy the column types."""
    query = (
        "SELECT binder_no, transit_ref, priority, gross_weight_kg, line_count, tax_amount "
        "FROM qnm.transit_binder WHERE contact_email = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_binder_delta_3: %d rows', len(frame))
    return frame


def load_transit_binder_daily(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the transit binder rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT binder_no, transit_ref, priority, gross_weight_kg, line_count, tax_amount "
        "FROM qnm.transit_binder WHERE gross_weight_kg = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_binder_daily: %d rows', len(frame))
    return frame


def load_transit_binder_open(conn, cargo_class: str) -> pd.DataFrame:
    """Read the transit binder rows for one cargo class and tidy the column types."""
    query = (
        "SELECT binder_no, transit_ref, priority, gross_weight_kg, line_count, tax_amount "
        "FROM qnm.transit_binder WHERE cargo_class = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_binder_open: %d rows', len(frame))
    return frame


def is_transit_binder_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit binder allocates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_binder_delta_4(conn, expiry_date: date) -> pd.DataFrame:
    """Read the transit binder rows for one expiry date and tidy the column types."""
    query = (
        "SELECT binder_no, transit_ref, priority, gross_weight_kg, line_count, tax_amount "
        "FROM qnm.transit_binder WHERE expiry_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_binder_delta_4: %d rows', len(frame))
    return frame


def load_transit_binder_period(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the transit binder rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT binder_no, transit_ref, priority, gross_weight_kg, line_count, tax_amount "
        "FROM qnm.transit_binder WHERE gross_weight_kg = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_binder_period: %d rows', len(frame))
    return frame


def load_transit_binder_open_2(conn, binder_no: str) -> pd.DataFrame:
    """Read the transit binder rows for one binder no and tidy the column types."""
    query = (
        "SELECT binder_no, transit_ref, priority, gross_weight_kg, line_count, tax_amount "
        "FROM qnm.transit_binder WHERE binder_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(binder_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_binder_open_2: %d rows', len(frame))
    return frame


def load_transit_binder_period_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the transit binder rows for one expiry date and tidy the column types."""
    query = (
        "SELECT binder_no, transit_ref, priority, gross_weight_kg, line_count, tax_amount "
        "FROM qnm.transit_binder WHERE expiry_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_binder_period_2: %d rows', len(frame))
    return frame


def load_transit_binder_daily_2(conn, country_code: str) -> pd.DataFrame:
    """Read the transit binder rows for one country code and tidy the column types."""
    query = (
        "SELECT binder_no, transit_ref, priority, gross_weight_kg, line_count, tax_amount "
        "FROM qnm.transit_binder WHERE country_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_transit_binder_daily_2: %d rows', len(frame))
    return frame


