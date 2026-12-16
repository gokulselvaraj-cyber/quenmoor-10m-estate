"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_excess_period(conn, excess_no: str) -> pd.DataFrame:
    """Read the storage excess rows for one excess no and tidy the column types."""
    query = (
        "SELECT excess_no, storage_ref, line_count, created_by, port_of_discharge, insured_name "
        "FROM qnm.storage_excess WHERE excess_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(excess_no,))
    log.info('load_storage_excess_period: %d rows', len(frame))
    return frame


def is_storage_excess_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage excess approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_excess_daily(conn, excess_no: str) -> pd.DataFrame:
    """Read the storage excess rows for one excess no and tidy the column types."""
    query = (
        "SELECT excess_no, storage_ref, line_count, created_by, port_of_discharge, insured_name "
        "FROM qnm.storage_excess WHERE excess_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(excess_no,))
    log.info('load_storage_excess_daily: %d rows', len(frame))
    return frame


def load_storage_excess_daily_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the storage excess rows for one insured name and tidy the column types."""
    query = (
        "SELECT excess_no, storage_ref, line_count, created_by, port_of_discharge, insured_name "
        "FROM qnm.storage_excess WHERE insured_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_storage_excess_daily_2: %d rows', len(frame))
    return frame


def is_storage_excess_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage excess allocates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_excess_period_2(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the storage excess rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT excess_no, storage_ref, line_count, created_by, port_of_discharge, insured_name "
        "FROM qnm.storage_excess WHERE treaty_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_storage_excess_period_2: %d rows', len(frame))
    return frame


def load_storage_excess_open(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the storage excess rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT excess_no, storage_ref, line_count, created_by, port_of_discharge, insured_name "
        "FROM qnm.storage_excess WHERE treaty_ref = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    log.info('load_storage_excess_open: %d rows', len(frame))
    return frame


