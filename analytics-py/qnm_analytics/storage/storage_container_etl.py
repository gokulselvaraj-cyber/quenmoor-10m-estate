"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_container_open(conn, vessel_name: str) -> pd.DataFrame:
    """Read the storage container rows for one vessel name and tidy the column types."""
    query = (
        "SELECT container_no, storage_ref, expiry_date, created_by, approved_flag, vessel_name "
        "FROM qnm.storage_container WHERE vessel_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_storage_container_open: %d rows', len(frame))
    return frame


def load_storage_container_open_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the storage container rows for one approved flag and tidy the column types."""
    query = (
        "SELECT container_no, storage_ref, expiry_date, created_by, approved_flag, vessel_name "
        "FROM qnm.storage_container WHERE approved_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_storage_container_open_2: %d rows', len(frame))
    return frame


def load_storage_container_daily(conn, created_by: str) -> pd.DataFrame:
    """Read the storage container rows for one created by and tidy the column types."""
    query = (
        "SELECT container_no, storage_ref, expiry_date, created_by, approved_flag, vessel_name "
        "FROM qnm.storage_container WHERE created_by = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_storage_container_daily: %d rows', len(frame))
    return frame


def load_storage_container_open_3(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the storage container rows for one approved flag and tidy the column types."""
    query = (
        "SELECT container_no, storage_ref, expiry_date, created_by, approved_flag, vessel_name "
        "FROM qnm.storage_container WHERE approved_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_storage_container_open_3: %d rows', len(frame))
    return frame


