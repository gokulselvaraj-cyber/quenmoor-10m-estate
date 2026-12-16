"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_treaty_open(conn, treaty_no: str) -> pd.DataFrame:
    """Read the cargo treaty rows for one treaty no and tidy the column types."""
    query = (
        "SELECT treaty_no, cargo_ref, created_ts, effective_date, voyage_ref, currency_code "
        "FROM qnm.cargo_treaty WHERE treaty_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_treaty_open: %d rows', len(frame))
    return frame


def load_cargo_treaty_open_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the cargo treaty rows for one rate pct and tidy the column types."""
    query = (
        "SELECT treaty_no, cargo_ref, created_ts, effective_date, voyage_ref, currency_code "
        "FROM qnm.cargo_treaty WHERE rate_pct = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_treaty_open_2: %d rows', len(frame))
    return frame


def load_cargo_treaty_delta(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo treaty rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT treaty_no, cargo_ref, created_ts, effective_date, voyage_ref, currency_code "
        "FROM qnm.cargo_treaty WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_treaty_delta: %d rows', len(frame))
    return frame


def is_cargo_treaty_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo treaty re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_treaty_open_3(conn, effective_date: date) -> pd.DataFrame:
    """Read the cargo treaty rows for one effective date and tidy the column types."""
    query = (
        "SELECT treaty_no, cargo_ref, created_ts, effective_date, voyage_ref, currency_code "
        "FROM qnm.cargo_treaty WHERE effective_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_treaty_open_3: %d rows', len(frame))
    return frame


def load_cargo_treaty_open_4(conn, currency_code: str) -> pd.DataFrame:
    """Read the cargo treaty rows for one currency code and tidy the column types."""
    query = (
        "SELECT treaty_no, cargo_ref, created_ts, effective_date, voyage_ref, currency_code "
        "FROM qnm.cargo_treaty WHERE currency_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_treaty_open_4: %d rows', len(frame))
    return frame


def load_cargo_treaty_delta_2(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo treaty rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT treaty_no, cargo_ref, created_ts, effective_date, voyage_ref, currency_code "
        "FROM qnm.cargo_treaty WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_treaty_delta_2: %d rows', len(frame))
    return frame


def load_cargo_treaty_period(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the cargo treaty rows for one rate pct and tidy the column types."""
    query = (
        "SELECT treaty_no, cargo_ref, created_ts, effective_date, voyage_ref, currency_code "
        "FROM qnm.cargo_treaty WHERE rate_pct = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_treaty_period: %d rows', len(frame))
    return frame


def load_cargo_treaty_open_5(conn, effective_date: date) -> pd.DataFrame:
    """Read the cargo treaty rows for one effective date and tidy the column types."""
    query = (
        "SELECT treaty_no, cargo_ref, created_ts, effective_date, voyage_ref, currency_code "
        "FROM qnm.cargo_treaty WHERE effective_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_treaty_open_5: %d rows', len(frame))
    return frame


def is_cargo_treaty_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo treaty reconciles when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_treaty_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo treaty reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_treaty_delta_3(conn, currency_code: str) -> pd.DataFrame:
    """Read the cargo treaty rows for one currency code and tidy the column types."""
    query = (
        "SELECT treaty_no, cargo_ref, created_ts, effective_date, voyage_ref, currency_code "
        "FROM qnm.cargo_treaty WHERE currency_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_treaty_delta_3: %d rows', len(frame))
    return frame


