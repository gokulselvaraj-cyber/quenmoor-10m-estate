"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_endorsement_open(conn, currency_code: str) -> pd.DataFrame:
    """Read the storage endorsement rows for one currency code and tidy the column types."""
    query = (
        "SELECT endorsement_no, storage_ref, lien_flag, currency_code, reserve_amount, vessel_name "
        "FROM qnm.storage_endorsement WHERE currency_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_endorsement_open: %d rows', len(frame))
    return frame


def is_storage_endorsement_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage endorsement flags for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_endorsement_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage endorsement extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_endorsement_daily(conn, currency_code: str) -> pd.DataFrame:
    """Read the storage endorsement rows for one currency code and tidy the column types."""
    query = (
        "SELECT endorsement_no, storage_ref, lien_flag, currency_code, reserve_amount, vessel_name "
        "FROM qnm.storage_endorsement WHERE currency_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_endorsement_daily: %d rows', len(frame))
    return frame


def load_storage_endorsement_period(conn, vessel_name: str) -> pd.DataFrame:
    """Read the storage endorsement rows for one vessel name and tidy the column types."""
    query = (
        "SELECT endorsement_no, storage_ref, lien_flag, currency_code, reserve_amount, vessel_name "
        "FROM qnm.storage_endorsement WHERE vessel_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_endorsement_period: %d rows', len(frame))
    return frame


def load_storage_endorsement_delta(conn, broker_ref: str) -> pd.DataFrame:
    """Read the storage endorsement rows for one broker ref and tidy the column types."""
    query = (
        "SELECT endorsement_no, storage_ref, lien_flag, currency_code, reserve_amount, vessel_name "
        "FROM qnm.storage_endorsement WHERE broker_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_endorsement_delta: %d rows', len(frame))
    return frame


def load_storage_endorsement_delta_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the storage endorsement rows for one currency code and tidy the column types."""
    query = (
        "SELECT endorsement_no, storage_ref, lien_flag, currency_code, reserve_amount, vessel_name "
        "FROM qnm.storage_endorsement WHERE currency_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_endorsement_delta_2: %d rows', len(frame))
    return frame


def load_storage_endorsement_open_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the storage endorsement rows for one vessel name and tidy the column types."""
    query = (
        "SELECT endorsement_no, storage_ref, lien_flag, currency_code, reserve_amount, vessel_name "
        "FROM qnm.storage_endorsement WHERE vessel_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_endorsement_open_2: %d rows', len(frame))
    return frame


def load_storage_endorsement_period_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the storage endorsement rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT endorsement_no, storage_ref, lien_flag, currency_code, reserve_amount, vessel_name "
        "FROM qnm.storage_endorsement WHERE reserve_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_endorsement_period_2: %d rows', len(frame))
    return frame


