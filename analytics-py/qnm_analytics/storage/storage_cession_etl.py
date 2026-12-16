"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_cession_daily(conn, currency_code: str) -> pd.DataFrame:
    """Read the storage cession rows for one currency code and tidy the column types."""
    query = (
        "SELECT cession_no, storage_ref, approved_flag, reserve_amount, currency_code, status_code "
        "FROM qnm.storage_cession WHERE currency_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_cession_daily: %d rows', len(frame))
    return frame


def load_storage_cession_delta(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the storage cession rows for one created ts and tidy the column types."""
    query = (
        "SELECT cession_no, storage_ref, approved_flag, reserve_amount, currency_code, status_code "
        "FROM qnm.storage_cession WHERE created_ts = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_cession_delta: %d rows', len(frame))
    return frame


def load_storage_cession_period(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage cession rows for one storage ref and tidy the column types."""
    query = (
        "SELECT cession_no, storage_ref, approved_flag, reserve_amount, currency_code, status_code "
        "FROM qnm.storage_cession WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_cession_period: %d rows', len(frame))
    return frame


def load_storage_cession_period_2(conn, cession_no: str) -> pd.DataFrame:
    """Read the storage cession rows for one cession no and tidy the column types."""
    query = (
        "SELECT cession_no, storage_ref, approved_flag, reserve_amount, currency_code, status_code "
        "FROM qnm.storage_cession WHERE cession_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(cession_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_cession_period_2: %d rows', len(frame))
    return frame


