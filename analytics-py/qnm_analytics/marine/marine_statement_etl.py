"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_statement_open(conn, status_code: str) -> pd.DataFrame:
    """Read the marine statement rows for one status code and tidy the column types."""
    query = (
        "SELECT statement_no, marine_ref, reserve_amount, vessel_name, surveyor_ref, created_ts "
        "FROM qnm.marine_statement WHERE status_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_marine_statement_open: %d rows', len(frame))
    return frame


def load_marine_statement_open_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the marine statement rows for one vessel name and tidy the column types."""
    query = (
        "SELECT statement_no, marine_ref, reserve_amount, vessel_name, surveyor_ref, created_ts "
        "FROM qnm.marine_statement WHERE vessel_name = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_marine_statement_open_2: %d rows', len(frame))
    return frame


def is_marine_statement_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine statement loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_statement_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine statement recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_marine_statement_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine statement recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_statement_open_3(conn, statement_no: str) -> pd.DataFrame:
    """Read the marine statement rows for one statement no and tidy the column types."""
    query = (
        "SELECT statement_no, marine_ref, reserve_amount, vessel_name, surveyor_ref, created_ts "
        "FROM qnm.marine_statement WHERE statement_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(statement_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_marine_statement_open_3: %d rows', len(frame))
    return frame


def load_marine_statement_delta(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the marine statement rows for one port of loading and tidy the column types."""
    query = (
        "SELECT statement_no, marine_ref, reserve_amount, vessel_name, surveyor_ref, created_ts "
        "FROM qnm.marine_statement WHERE port_of_loading = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_marine_statement_delta: %d rows', len(frame))
    return frame


def load_marine_statement_open_4(conn, container_count: int) -> pd.DataFrame:
    """Read the marine statement rows for one container count and tidy the column types."""
    query = (
        "SELECT statement_no, marine_ref, reserve_amount, vessel_name, surveyor_ref, created_ts "
        "FROM qnm.marine_statement WHERE container_count = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_marine_statement_open_4: %d rows', len(frame))
    return frame


def is_marine_statement_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine statement loads for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_statement_open_5(conn, vessel_name: str) -> pd.DataFrame:
    """Read the marine statement rows for one vessel name and tidy the column types."""
    query = (
        "SELECT statement_no, marine_ref, reserve_amount, vessel_name, surveyor_ref, created_ts "
        "FROM qnm.marine_statement WHERE vessel_name = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_marine_statement_open_5: %d rows', len(frame))
    return frame


