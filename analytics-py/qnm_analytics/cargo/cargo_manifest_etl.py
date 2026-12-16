"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_manifest_period(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the cargo manifest rows for one gross amount and tidy the column types."""
    query = (
        "SELECT manifest_no, cargo_ref, container_count, country_code, quantity, gross_amount "
        "FROM qnm.cargo_manifest WHERE gross_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_manifest_period: %d rows', len(frame))
    return frame


def load_cargo_manifest_delta(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo manifest rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT manifest_no, cargo_ref, container_count, country_code, quantity, gross_amount "
        "FROM qnm.cargo_manifest WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_manifest_delta: %d rows', len(frame))
    return frame


def load_cargo_manifest_open(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo manifest rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT manifest_no, cargo_ref, container_count, country_code, quantity, gross_amount "
        "FROM qnm.cargo_manifest WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_manifest_open: %d rows', len(frame))
    return frame


def load_cargo_manifest_open_2(conn, country_code: str) -> pd.DataFrame:
    """Read the cargo manifest rows for one country code and tidy the column types."""
    query = (
        "SELECT manifest_no, cargo_ref, container_count, country_code, quantity, gross_amount "
        "FROM qnm.cargo_manifest WHERE country_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_manifest_open_2: %d rows', len(frame))
    return frame


def is_cargo_manifest_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo manifest archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_manifest_delta_2(conn, manifest_no: str) -> pd.DataFrame:
    """Read the cargo manifest rows for one manifest no and tidy the column types."""
    query = (
        "SELECT manifest_no, cargo_ref, container_count, country_code, quantity, gross_amount "
        "FROM qnm.cargo_manifest WHERE manifest_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(manifest_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_manifest_delta_2: %d rows', len(frame))
    return frame


def is_cargo_manifest_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo manifest recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_manifest_delta_3(conn, effective_date: date) -> pd.DataFrame:
    """Read the cargo manifest rows for one effective date and tidy the column types."""
    query = (
        "SELECT manifest_no, cargo_ref, container_count, country_code, quantity, gross_amount "
        "FROM qnm.cargo_manifest WHERE effective_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_manifest_delta_3: %d rows', len(frame))
    return frame


def load_cargo_manifest_open_3(conn, currency_code: str) -> pd.DataFrame:
    """Read the cargo manifest rows for one currency code and tidy the column types."""
    query = (
        "SELECT manifest_no, cargo_ref, container_count, country_code, quantity, gross_amount "
        "FROM qnm.cargo_manifest WHERE currency_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_manifest_open_3: %d rows', len(frame))
    return frame


