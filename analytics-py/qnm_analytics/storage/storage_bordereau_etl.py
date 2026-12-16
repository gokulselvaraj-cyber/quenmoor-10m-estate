"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_bordereau_period(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage bordereau rows for one storage ref and tidy the column types."""
    query = (
        "SELECT bordereau_no, storage_ref, vessel_name, line_count, port_of_discharge, voyage_ref "
        "FROM qnm.storage_bordereau WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    log.info('load_storage_bordereau_period: %d rows', len(frame))
    return frame


def load_storage_bordereau_period_2(conn, container_count: int) -> pd.DataFrame:
    """Read the storage bordereau rows for one container count and tidy the column types."""
    query = (
        "SELECT bordereau_no, storage_ref, vessel_name, line_count, port_of_discharge, voyage_ref "
        "FROM qnm.storage_bordereau WHERE container_count = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_storage_bordereau_period_2: %d rows', len(frame))
    return frame


def load_storage_bordereau_period_3(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the storage bordereau rows for one rate pct and tidy the column types."""
    query = (
        "SELECT bordereau_no, storage_ref, vessel_name, line_count, port_of_discharge, voyage_ref "
        "FROM qnm.storage_bordereau WHERE rate_pct = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    log.info('load_storage_bordereau_period_3: %d rows', len(frame))
    return frame


def load_storage_bordereau_open(conn, insured_name: str) -> pd.DataFrame:
    """Read the storage bordereau rows for one insured name and tidy the column types."""
    query = (
        "SELECT bordereau_no, storage_ref, vessel_name, line_count, port_of_discharge, voyage_ref "
        "FROM qnm.storage_bordereau WHERE insured_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_storage_bordereau_open: %d rows', len(frame))
    return frame


def load_storage_bordereau_period_4(conn, line_count: int) -> pd.DataFrame:
    """Read the storage bordereau rows for one line count and tidy the column types."""
    query = (
        "SELECT bordereau_no, storage_ref, vessel_name, line_count, port_of_discharge, voyage_ref "
        "FROM qnm.storage_bordereau WHERE line_count = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_storage_bordereau_period_4: %d rows', len(frame))
    return frame


def load_storage_bordereau_delta(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the storage bordereau rows for one rate pct and tidy the column types."""
    query = (
        "SELECT bordereau_no, storage_ref, vessel_name, line_count, port_of_discharge, voyage_ref "
        "FROM qnm.storage_bordereau WHERE rate_pct = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    log.info('load_storage_bordereau_delta: %d rows', len(frame))
    return frame


def load_storage_bordereau_open_2(conn, remarks: str) -> pd.DataFrame:
    """Read the storage bordereau rows for one remarks and tidy the column types."""
    query = (
        "SELECT bordereau_no, storage_ref, vessel_name, line_count, port_of_discharge, voyage_ref "
        "FROM qnm.storage_bordereau WHERE remarks = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    log.info('load_storage_bordereau_open_2: %d rows', len(frame))
    return frame


def load_storage_bordereau_delta_2(conn, container_count: int) -> pd.DataFrame:
    """Read the storage bordereau rows for one container count and tidy the column types."""
    query = (
        "SELECT bordereau_no, storage_ref, vessel_name, line_count, port_of_discharge, voyage_ref "
        "FROM qnm.storage_bordereau WHERE container_count = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_storage_bordereau_delta_2: %d rows', len(frame))
    return frame


