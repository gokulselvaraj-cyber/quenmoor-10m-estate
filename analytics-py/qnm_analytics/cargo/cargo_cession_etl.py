"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_cession_period(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the cargo cession rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT cession_no, cargo_ref, priority, country_code, treaty_ref, quantity "
        "FROM qnm.cargo_cession WHERE deductible_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    log.info('load_cargo_cession_period: %d rows', len(frame))
    return frame


def load_cargo_cession_daily(conn, priority: int) -> pd.DataFrame:
    """Read the cargo cession rows for one priority and tidy the column types."""
    query = (
        "SELECT cession_no, cargo_ref, priority, country_code, treaty_ref, quantity "
        "FROM qnm.cargo_cession WHERE priority = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_cargo_cession_daily: %d rows', len(frame))
    return frame


def is_cargo_cession_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo cession validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_cession_open(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo cession rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT cession_no, cargo_ref, priority, country_code, treaty_ref, quantity "
        "FROM qnm.cargo_cession WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    log.info('load_cargo_cession_open: %d rows', len(frame))
    return frame


def load_cargo_cession_period_2(conn, cession_no: str) -> pd.DataFrame:
    """Read the cargo cession rows for one cession no and tidy the column types."""
    query = (
        "SELECT cession_no, cargo_ref, priority, country_code, treaty_ref, quantity "
        "FROM qnm.cargo_cession WHERE cession_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cession_no,))
    log.info('load_cargo_cession_period_2: %d rows', len(frame))
    return frame


def load_cargo_cession_daily_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the cargo cession rows for one rate pct and tidy the column types."""
    query = (
        "SELECT cession_no, cargo_ref, priority, country_code, treaty_ref, quantity "
        "FROM qnm.cargo_cession WHERE rate_pct = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    log.info('load_cargo_cession_daily_2: %d rows', len(frame))
    return frame


def load_cargo_cession_delta(conn, remarks: str) -> pd.DataFrame:
    """Read the cargo cession rows for one remarks and tidy the column types."""
    query = (
        "SELECT cession_no, cargo_ref, priority, country_code, treaty_ref, quantity "
        "FROM qnm.cargo_cession WHERE remarks = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_cargo_cession_delta: %d rows', len(frame))
    return frame


def is_cargo_cession_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo cession approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_cession_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo cession allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_cession_open_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the cargo cession rows for one gross amount and tidy the column types."""
    query = (
        "SELECT cession_no, cargo_ref, priority, country_code, treaty_ref, quantity "
        "FROM qnm.cargo_cession WHERE gross_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    log.info('load_cargo_cession_open_2: %d rows', len(frame))
    return frame


def load_cargo_cession_period_3(conn, cession_no: str) -> pd.DataFrame:
    """Read the cargo cession rows for one cession no and tidy the column types."""
    query = (
        "SELECT cession_no, cargo_ref, priority, country_code, treaty_ref, quantity "
        "FROM qnm.cargo_cession WHERE cession_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cession_no,))
    log.info('load_cargo_cession_period_3: %d rows', len(frame))
    return frame


def is_cargo_cession_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo cession flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


