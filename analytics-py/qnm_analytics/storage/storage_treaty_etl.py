"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_treaty_open(conn, treaty_no: str) -> pd.DataFrame:
    """Read the storage treaty rows for one treaty no and tidy the column types."""
    query = (
        "SELECT treaty_no, storage_ref, insured_name, priority, approved_flag, treaty_ref "
        "FROM qnm.storage_treaty WHERE treaty_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_no,))
    log.info('load_storage_treaty_open: %d rows', len(frame))
    return frame


def load_storage_treaty_open_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the storage treaty rows for one vessel name and tidy the column types."""
    query = (
        "SELECT treaty_no, storage_ref, insured_name, priority, approved_flag, treaty_ref "
        "FROM qnm.storage_treaty WHERE vessel_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_storage_treaty_open_2: %d rows', len(frame))
    return frame


def load_storage_treaty_open_3(conn, storage_ref: str) -> pd.DataFrame:
    """Read the storage treaty rows for one storage ref and tidy the column types."""
    query = (
        "SELECT treaty_no, storage_ref, insured_name, priority, approved_flag, treaty_ref "
        "FROM qnm.storage_treaty WHERE storage_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(storage_ref,))
    log.info('load_storage_treaty_open_3: %d rows', len(frame))
    return frame


def load_storage_treaty_open_4(conn, treaty_no: str) -> pd.DataFrame:
    """Read the storage treaty rows for one treaty no and tidy the column types."""
    query = (
        "SELECT treaty_no, storage_ref, insured_name, priority, approved_flag, treaty_ref "
        "FROM qnm.storage_treaty WHERE treaty_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_no,))
    log.info('load_storage_treaty_open_4: %d rows', len(frame))
    return frame


def load_storage_treaty_delta(conn, insured_name: str) -> pd.DataFrame:
    """Read the storage treaty rows for one insured name and tidy the column types."""
    query = (
        "SELECT treaty_no, storage_ref, insured_name, priority, approved_flag, treaty_ref "
        "FROM qnm.storage_treaty WHERE insured_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_storage_treaty_delta: %d rows', len(frame))
    return frame


def load_storage_treaty_delta_2(conn, treaty_no: str) -> pd.DataFrame:
    """Read the storage treaty rows for one treaty no and tidy the column types."""
    query = (
        "SELECT treaty_no, storage_ref, insured_name, priority, approved_flag, treaty_ref "
        "FROM qnm.storage_treaty WHERE treaty_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_no,))
    log.info('load_storage_treaty_delta_2: %d rows', len(frame))
    return frame


