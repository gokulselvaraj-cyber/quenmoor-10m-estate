"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_ledger_open(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the offshore ledger rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT ledger_no, offshore_ref, lien_flag, deductible_amount, reserve_amount, cargo_class "
        "FROM qnm.offshore_ledger WHERE deductible_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_ledger_open: %d rows', len(frame))
    return frame


def is_offshore_ledger_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore ledger enriches for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_ledger_open_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the offshore ledger rows for one insured name and tidy the column types."""
    query = (
        "SELECT ledger_no, offshore_ref, lien_flag, deductible_amount, reserve_amount, cargo_class "
        "FROM qnm.offshore_ledger WHERE insured_name = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_ledger_open_2: %d rows', len(frame))
    return frame


def load_offshore_ledger_period(conn, broker_ref: str) -> pd.DataFrame:
    """Read the offshore ledger rows for one broker ref and tidy the column types."""
    query = (
        "SELECT ledger_no, offshore_ref, lien_flag, deductible_amount, reserve_amount, cargo_class "
        "FROM qnm.offshore_ledger WHERE broker_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_ledger_period: %d rows', len(frame))
    return frame


def load_offshore_ledger_daily(conn, cargo_class: str) -> pd.DataFrame:
    """Read the offshore ledger rows for one cargo class and tidy the column types."""
    query = (
        "SELECT ledger_no, offshore_ref, lien_flag, deductible_amount, reserve_amount, cargo_class "
        "FROM qnm.offshore_ledger WHERE cargo_class = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_ledger_daily: %d rows', len(frame))
    return frame


def is_offshore_ledger_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore ledger archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_ledger_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore ledger loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_ledger_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore ledger reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_ledger_open_3(conn, broker_ref: str) -> pd.DataFrame:
    """Read the offshore ledger rows for one broker ref and tidy the column types."""
    query = (
        "SELECT ledger_no, offshore_ref, lien_flag, deductible_amount, reserve_amount, cargo_class "
        "FROM qnm.offshore_ledger WHERE broker_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_ledger_open_3: %d rows', len(frame))
    return frame


def load_offshore_ledger_open_4(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the offshore ledger rows for one updated ts and tidy the column types."""
    query = (
        "SELECT ledger_no, offshore_ref, lien_flag, deductible_amount, reserve_amount, cargo_class "
        "FROM qnm.offshore_ledger WHERE updated_ts = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_ledger_open_4: %d rows', len(frame))
    return frame


def load_offshore_ledger_open_5(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the offshore ledger rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT ledger_no, offshore_ref, lien_flag, deductible_amount, reserve_amount, cargo_class "
        "FROM qnm.offshore_ledger WHERE deductible_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_ledger_open_5: %d rows', len(frame))
    return frame


def load_offshore_ledger_period_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the offshore ledger rows for one insured name and tidy the column types."""
    query = (
        "SELECT ledger_no, offshore_ref, lien_flag, deductible_amount, reserve_amount, cargo_class "
        "FROM qnm.offshore_ledger WHERE insured_name = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_ledger_period_2: %d rows', len(frame))
    return frame


