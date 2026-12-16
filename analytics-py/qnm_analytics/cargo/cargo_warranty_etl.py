"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_warranty_open(conn, country_code: str) -> pd.DataFrame:
    """Read the cargo warranty rows for one country code and tidy the column types."""
    query = (
        "SELECT warranty_no, cargo_ref, gross_amount, quantity, line_count, created_ts "
        "FROM qnm.cargo_warranty WHERE country_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_warranty_open: %d rows', len(frame))
    return frame


def load_cargo_warranty_open_2(conn, country_code: str) -> pd.DataFrame:
    """Read the cargo warranty rows for one country code and tidy the column types."""
    query = (
        "SELECT warranty_no, cargo_ref, gross_amount, quantity, line_count, created_ts "
        "FROM qnm.cargo_warranty WHERE country_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_warranty_open_2: %d rows', len(frame))
    return frame


def is_cargo_warranty_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo warranty approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_warranty_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo warranty loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_warranty_daily(conn, quantity: int) -> pd.DataFrame:
    """Read the cargo warranty rows for one quantity and tidy the column types."""
    query = (
        "SELECT warranty_no, cargo_ref, gross_amount, quantity, line_count, created_ts "
        "FROM qnm.cargo_warranty WHERE quantity = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_warranty_daily: %d rows', len(frame))
    return frame


def load_cargo_warranty_delta(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the cargo warranty rows for one gross amount and tidy the column types."""
    query = (
        "SELECT warranty_no, cargo_ref, gross_amount, quantity, line_count, created_ts "
        "FROM qnm.cargo_warranty WHERE gross_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_cargo_warranty_delta: %d rows', len(frame))
    return frame


def is_cargo_warranty_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo warranty re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_warranty_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo warranty screens for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_warranty_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo warranty reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


