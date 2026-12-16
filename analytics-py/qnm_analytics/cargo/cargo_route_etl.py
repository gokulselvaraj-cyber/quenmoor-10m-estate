"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_route_open(conn, line_count: int) -> pd.DataFrame:
    """Read the cargo route rows for one line count and tidy the column types."""
    query = (
        "SELECT route_no, cargo_ref, surveyor_ref, gross_weight_kg, lien_flag, insured_name "
        "FROM qnm.cargo_route WHERE line_count = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_route_open: %d rows', len(frame))
    return frame


def is_cargo_route_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo route loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_route_open_2(conn, route_no: str) -> pd.DataFrame:
    """Read the cargo route rows for one route no and tidy the column types."""
    query = (
        "SELECT route_no, cargo_ref, surveyor_ref, gross_weight_kg, lien_flag, insured_name "
        "FROM qnm.cargo_route WHERE route_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(route_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_route_open_2: %d rows', len(frame))
    return frame


def load_cargo_route_period(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the cargo route rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT route_no, cargo_ref, surveyor_ref, gross_weight_kg, lien_flag, insured_name "
        "FROM qnm.cargo_route WHERE surveyor_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_route_period: %d rows', len(frame))
    return frame


def is_cargo_route_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo route loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_route_delta(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the cargo route rows for one approved flag and tidy the column types."""
    query = (
        "SELECT route_no, cargo_ref, surveyor_ref, gross_weight_kg, lien_flag, insured_name "
        "FROM qnm.cargo_route WHERE approved_flag = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_route_delta: %d rows', len(frame))
    return frame


def is_cargo_route_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo route extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_route_daily(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo route rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT route_no, cargo_ref, surveyor_ref, gross_weight_kg, lien_flag, insured_name "
        "FROM qnm.cargo_route WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_cargo_route_daily: %d rows', len(frame))
    return frame


