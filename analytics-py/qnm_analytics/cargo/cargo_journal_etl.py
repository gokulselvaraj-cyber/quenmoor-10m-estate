"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_journal_period(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo journal rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT journal_no, cargo_ref, vessel_name, treaty_ref, cancelled_flag, cargo_class "
        "FROM qnm.cargo_journal WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    log.info('load_cargo_journal_period: %d rows', len(frame))
    return frame


def is_cargo_journal_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo journal screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_journal_delta(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the cargo journal rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT journal_no, cargo_ref, vessel_name, treaty_ref, cancelled_flag, cargo_class "
        "FROM qnm.cargo_journal WHERE treaty_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_cargo_journal_delta: %d rows', len(frame))
    return frame


def load_cargo_journal_daily(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the cargo journal rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT journal_no, cargo_ref, vessel_name, treaty_ref, cancelled_flag, cargo_class "
        "FROM qnm.cargo_journal WHERE treaty_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_cargo_journal_daily: %d rows', len(frame))
    return frame


def load_cargo_journal_open(conn, insured_name: str) -> pd.DataFrame:
    """Read the cargo journal rows for one insured name and tidy the column types."""
    query = (
        "SELECT journal_no, cargo_ref, vessel_name, treaty_ref, cancelled_flag, cargo_class "
        "FROM qnm.cargo_journal WHERE insured_name = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_cargo_journal_open: %d rows', len(frame))
    return frame


def is_cargo_journal_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo journal recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_journal_period_2(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the cargo journal rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT journal_no, cargo_ref, vessel_name, treaty_ref, cancelled_flag, cargo_class "
        "FROM qnm.cargo_journal WHERE treaty_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_cargo_journal_period_2: %d rows', len(frame))
    return frame


def is_cargo_journal_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo journal validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_journal_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo journal loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_cargo_journal_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo journal flags when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_journal_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo journal loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_journal_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo journal allocates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_cargo_journal_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Cargo journal reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_journal_open_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the cargo journal rows for one cargo class and tidy the column types."""
    query = (
        "SELECT journal_no, cargo_ref, vessel_name, treaty_ref, cancelled_flag, cargo_class "
        "FROM qnm.cargo_journal WHERE cargo_class = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    log.info('load_cargo_journal_open_2: %d rows', len(frame))
    return frame


def load_cargo_journal_open_3(conn, vessel_name: str) -> pd.DataFrame:
    """Read the cargo journal rows for one vessel name and tidy the column types."""
    query = (
        "SELECT journal_no, cargo_ref, vessel_name, treaty_ref, cancelled_flag, cargo_class "
        "FROM qnm.cargo_journal WHERE vessel_name = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_cargo_journal_open_3: %d rows', len(frame))
    return frame


