"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_voyage_open(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage voyage rows for one storage ref and tidy the column types."""
    query = (
        "SELECT voyage_no, storage_ref, approved_flag, deductible_amount, insured_name, voyage_ref "
        "FROM qnm.storage_voyage WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_storage_voyage_open: %d rows', len(frame))
    return frame


def load_storage_voyage_delta(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the storage voyage rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT voyage_no, storage_ref, approved_flag, deductible_amount, insured_name, voyage_ref "
        "FROM qnm.storage_voyage WHERE voyage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_storage_voyage_delta: %d rows', len(frame))
    return frame


def is_storage_voyage_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage voyage re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_voyage_delta_2(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage voyage rows for one storage ref and tidy the column types."""
    query = (
        "SELECT voyage_no, storage_ref, approved_flag, deductible_amount, insured_name, voyage_ref "
        "FROM qnm.storage_voyage WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_storage_voyage_delta_2: %d rows', len(frame))
    return frame


def load_storage_voyage_daily(conn, insured_name: str) -> pd.DataFrame:
    """Read the storage voyage rows for one insured name and tidy the column types."""
    query = (
        "SELECT voyage_no, storage_ref, approved_flag, deductible_amount, insured_name, voyage_ref "
        "FROM qnm.storage_voyage WHERE insured_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_storage_voyage_daily: %d rows', len(frame))
    return frame


def load_storage_voyage_open_2(conn, voyage_no: str) -> pd.DataFrame:
    """Read the storage voyage rows for one voyage no and tidy the column types."""
    query = (
        "SELECT voyage_no, storage_ref, approved_flag, deductible_amount, insured_name, voyage_ref "
        "FROM qnm.storage_voyage WHERE voyage_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_no,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_storage_voyage_open_2: %d rows', len(frame))
    return frame


def load_storage_voyage_daily_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the storage voyage rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT voyage_no, storage_ref, approved_flag, deductible_amount, insured_name, voyage_ref "
        "FROM qnm.storage_voyage WHERE deductible_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_storage_voyage_daily_2: %d rows', len(frame))
    return frame


def load_storage_voyage_daily_3(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the storage voyage rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT voyage_no, storage_ref, approved_flag, deductible_amount, insured_name, voyage_ref "
        "FROM qnm.storage_voyage WHERE deductible_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_storage_voyage_daily_3: %d rows', len(frame))
    return frame


