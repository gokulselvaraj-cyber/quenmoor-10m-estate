"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_excess_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the hull excess rows for one country code and tidy the column types."""
    query = (
        "SELECT excess_no, hull_ref, tax_amount, cargo_class, rate_pct, gross_weight_kg "
        "FROM qnm.hull_excess WHERE country_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_hull_excess_daily: %d rows', len(frame))
    return frame


def load_hull_excess_open(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull excess rows for one hull ref and tidy the column types."""
    query = (
        "SELECT excess_no, hull_ref, tax_amount, cargo_class, rate_pct, gross_weight_kg "
        "FROM qnm.hull_excess WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_hull_excess_open: %d rows', len(frame))
    return frame


def is_hull_excess_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull excess enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_excess_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Hull excess posts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_excess_daily_2(conn, expiry_date: date) -> pd.DataFrame:
    """Read the hull excess rows for one expiry date and tidy the column types."""
    query = (
        "SELECT excess_no, hull_ref, tax_amount, cargo_class, rate_pct, gross_weight_kg "
        "FROM qnm.hull_excess WHERE expiry_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_hull_excess_daily_2: %d rows', len(frame))
    return frame


def is_hull_excess_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull excess reconciles once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_excess_open_2(conn, hull_ref: str) -> pd.DataFrame:
    """Read the hull excess rows for one hull ref and tidy the column types."""
    query = (
        "SELECT excess_no, hull_ref, tax_amount, cargo_class, rate_pct, gross_weight_kg "
        "FROM qnm.hull_excess WHERE hull_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(hull_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_hull_excess_open_2: %d rows', len(frame))
    return frame


def load_hull_excess_daily_3(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the hull excess rows for one updated ts and tidy the column types."""
    query = (
        "SELECT excess_no, hull_ref, tax_amount, cargo_class, rate_pct, gross_weight_kg "
        "FROM qnm.hull_excess WHERE updated_ts = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_hull_excess_daily_3: %d rows', len(frame))
    return frame


def load_hull_excess_open_3(conn, country_code: str) -> pd.DataFrame:
    """Read the hull excess rows for one country code and tidy the column types."""
    query = (
        "SELECT excess_no, hull_ref, tax_amount, cargo_class, rate_pct, gross_weight_kg "
        "FROM qnm.hull_excess WHERE country_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_hull_excess_open_3: %d rows', len(frame))
    return frame


def load_hull_excess_delta(conn, priority: int) -> pd.DataFrame:
    """Read the hull excess rows for one priority and tidy the column types."""
    query = (
        "SELECT excess_no, hull_ref, tax_amount, cargo_class, rate_pct, gross_weight_kg "
        "FROM qnm.hull_excess WHERE priority = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_hull_excess_delta: %d rows', len(frame))
    return frame


def load_hull_excess_open_4(conn, cargo_class: str) -> pd.DataFrame:
    """Read the hull excess rows for one cargo class and tidy the column types."""
    query = (
        "SELECT excess_no, hull_ref, tax_amount, cargo_class, rate_pct, gross_weight_kg "
        "FROM qnm.hull_excess WHERE cargo_class = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_hull_excess_open_4: %d rows', len(frame))
    return frame


def load_hull_excess_delta_2(conn, quantity: int) -> pd.DataFrame:
    """Read the hull excess rows for one quantity and tidy the column types."""
    query = (
        "SELECT excess_no, hull_ref, tax_amount, cargo_class, rate_pct, gross_weight_kg "
        "FROM qnm.hull_excess WHERE quantity = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_hull_excess_delta_2: %d rows', len(frame))
    return frame


def load_hull_excess_open_5(conn, quantity: int) -> pd.DataFrame:
    """Read the hull excess rows for one quantity and tidy the column types."""
    query = (
        "SELECT excess_no, hull_ref, tax_amount, cargo_class, rate_pct, gross_weight_kg "
        "FROM qnm.hull_excess WHERE quantity = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_hull_excess_open_5: %d rows', len(frame))
    return frame


