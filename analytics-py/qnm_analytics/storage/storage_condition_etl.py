"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_condition_daily(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the storage condition rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT condition_no, storage_ref, lien_flag, expiry_date, voyage_ref, vessel_name "
        "FROM qnm.storage_condition WHERE treaty_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_storage_condition_daily: %d rows', len(frame))
    return frame


def load_storage_condition_delta(conn, vessel_name: str) -> pd.DataFrame:
    """Read the storage condition rows for one vessel name and tidy the column types."""
    query = (
        "SELECT condition_no, storage_ref, lien_flag, expiry_date, voyage_ref, vessel_name "
        "FROM qnm.storage_condition WHERE vessel_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_storage_condition_delta: %d rows', len(frame))
    return frame


def load_storage_condition_delta_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the storage condition rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT condition_no, storage_ref, lien_flag, expiry_date, voyage_ref, vessel_name "
        "FROM qnm.storage_condition WHERE voyage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_storage_condition_delta_2: %d rows', len(frame))
    return frame


def load_storage_condition_open(conn, vessel_name: str) -> pd.DataFrame:
    """Read the storage condition rows for one vessel name and tidy the column types."""
    query = (
        "SELECT condition_no, storage_ref, lien_flag, expiry_date, voyage_ref, vessel_name "
        "FROM qnm.storage_condition WHERE vessel_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_storage_condition_open: %d rows', len(frame))
    return frame


