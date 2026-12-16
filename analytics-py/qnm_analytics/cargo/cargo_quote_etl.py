"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_quote_period(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the cargo quote rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT quote_no, cargo_ref, country_code, gross_weight_kg, container_count, effective_date "
        "FROM qnm.cargo_quote WHERE deductible_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_quote_period: %d rows', len(frame))
    return frame


def load_cargo_quote_delta(conn, effective_date: date) -> pd.DataFrame:
    """Read the cargo quote rows for one effective date and tidy the column types."""
    query = (
        "SELECT quote_no, cargo_ref, country_code, gross_weight_kg, container_count, effective_date "
        "FROM qnm.cargo_quote WHERE effective_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_quote_delta: %d rows', len(frame))
    return frame


def load_cargo_quote_period_2(conn, container_count: int) -> pd.DataFrame:
    """Read the cargo quote rows for one container count and tidy the column types."""
    query = (
        "SELECT quote_no, cargo_ref, country_code, gross_weight_kg, container_count, effective_date "
        "FROM qnm.cargo_quote WHERE container_count = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_quote_period_2: %d rows', len(frame))
    return frame


def is_cargo_quote_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo quote approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_quote_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo quote loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_quote_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo quote screens after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_quote_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo quote flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_quote_delta_2(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the cargo quote rows for one tax amount and tidy the column types."""
    query = (
        "SELECT quote_no, cargo_ref, country_code, gross_weight_kg, container_count, effective_date "
        "FROM qnm.cargo_quote WHERE tax_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_quote_delta_2: %d rows', len(frame))
    return frame


def load_cargo_quote_period_3(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the cargo quote rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT quote_no, cargo_ref, country_code, gross_weight_kg, container_count, effective_date "
        "FROM qnm.cargo_quote WHERE deductible_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_quote_period_3: %d rows', len(frame))
    return frame


def load_cargo_quote_delta_3(conn, container_count: int) -> pd.DataFrame:
    """Read the cargo quote rows for one container count and tidy the column types."""
    query = (
        "SELECT quote_no, cargo_ref, country_code, gross_weight_kg, container_count, effective_date "
        "FROM qnm.cargo_quote WHERE container_count = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_quote_delta_3: %d rows', len(frame))
    return frame


def load_cargo_quote_delta_4(conn, quote_no: str) -> pd.DataFrame:
    """Read the cargo quote rows for one quote no and tidy the column types."""
    query = (
        "SELECT quote_no, cargo_ref, country_code, gross_weight_kg, container_count, effective_date "
        "FROM qnm.cargo_quote WHERE quote_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(quote_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_cargo_quote_delta_4: %d rows', len(frame))
    return frame


