"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_salvage_open(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage salvage rows for one storage ref and tidy the column types."""
    query = (
        "SELECT salvage_no, storage_ref, cargo_class, deductible_amount, currency_code, surveyor_ref "
        "FROM qnm.storage_salvage WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_storage_salvage_open: %d rows', len(frame))
    return frame


def load_storage_salvage_delta(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the storage salvage rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT salvage_no, storage_ref, cargo_class, deductible_amount, currency_code, surveyor_ref "
        "FROM qnm.storage_salvage WHERE deductible_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_storage_salvage_delta: %d rows', len(frame))
    return frame


def is_storage_salvage_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage salvage recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_salvage_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage salvage enriches when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_salvage_period(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the storage salvage rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT salvage_no, storage_ref, cargo_class, deductible_amount, currency_code, surveyor_ref "
        "FROM qnm.storage_salvage WHERE surveyor_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_storage_salvage_period: %d rows', len(frame))
    return frame


def load_storage_salvage_daily(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the storage salvage rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT salvage_no, storage_ref, cargo_class, deductible_amount, currency_code, surveyor_ref "
        "FROM qnm.storage_salvage WHERE surveyor_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_storage_salvage_daily: %d rows', len(frame))
    return frame


def load_storage_salvage_delta_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the storage salvage rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT salvage_no, storage_ref, cargo_class, deductible_amount, currency_code, surveyor_ref "
        "FROM qnm.storage_salvage WHERE deductible_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_storage_salvage_delta_2: %d rows', len(frame))
    return frame


def load_storage_salvage_daily_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the storage salvage rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT salvage_no, storage_ref, cargo_class, deductible_amount, currency_code, surveyor_ref "
        "FROM qnm.storage_salvage WHERE deductible_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_storage_salvage_daily_2: %d rows', len(frame))
    return frame


def is_storage_salvage_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage salvage validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_salvage_period_2(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage salvage rows for one storage ref and tidy the column types."""
    query = (
        "SELECT salvage_no, storage_ref, cargo_class, deductible_amount, currency_code, surveyor_ref "
        "FROM qnm.storage_salvage WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_storage_salvage_period_2: %d rows', len(frame))
    return frame


def load_storage_salvage_daily_3(conn, contact_email: str) -> pd.DataFrame:
    """Read the storage salvage rows for one contact email and tidy the column types."""
    query = (
        "SELECT salvage_no, storage_ref, cargo_class, deductible_amount, currency_code, surveyor_ref "
        "FROM qnm.storage_salvage WHERE contact_email = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_storage_salvage_daily_3: %d rows', len(frame))
    return frame


