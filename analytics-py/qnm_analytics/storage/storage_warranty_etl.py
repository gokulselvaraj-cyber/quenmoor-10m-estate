"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_warranty_period(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the storage warranty rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT warranty_no, storage_ref, effective_date, surveyor_ref, gross_weight_kg, created_ts "
        "FROM qnm.storage_warranty WHERE surveyor_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_warranty_period: %d rows', len(frame))
    return frame


def load_storage_warranty_delta(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the storage warranty rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT warranty_no, storage_ref, effective_date, surveyor_ref, gross_weight_kg, created_ts "
        "FROM qnm.storage_warranty WHERE surveyor_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_warranty_delta: %d rows', len(frame))
    return frame


def load_storage_warranty_period_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the storage warranty rows for one effective date and tidy the column types."""
    query = (
        "SELECT warranty_no, storage_ref, effective_date, surveyor_ref, gross_weight_kg, created_ts "
        "FROM qnm.storage_warranty WHERE effective_date = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_warranty_period_2: %d rows', len(frame))
    return frame


def load_storage_warranty_daily(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the storage warranty rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT warranty_no, storage_ref, effective_date, surveyor_ref, gross_weight_kg, created_ts "
        "FROM qnm.storage_warranty WHERE surveyor_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_warranty_daily: %d rows', len(frame))
    return frame


def load_storage_warranty_delta_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the storage warranty rows for one lien flag and tidy the column types."""
    query = (
        "SELECT warranty_no, storage_ref, effective_date, surveyor_ref, gross_weight_kg, created_ts "
        "FROM qnm.storage_warranty WHERE lien_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_warranty_delta_2: %d rows', len(frame))
    return frame


def load_storage_warranty_daily_2(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the storage warranty rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT warranty_no, storage_ref, effective_date, surveyor_ref, gross_weight_kg, created_ts "
        "FROM qnm.storage_warranty WHERE reserve_amount = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_warranty_daily_2: %d rows', len(frame))
    return frame


