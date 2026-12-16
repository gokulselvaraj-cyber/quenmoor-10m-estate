"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_policy_delta(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the storage policy rows for one approved flag and tidy the column types."""
    query = (
        "SELECT policy_no, storage_ref, settlement_date, vessel_name, status_code, approved_flag "
        "FROM qnm.storage_policy WHERE approved_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_storage_policy_delta: %d rows', len(frame))
    return frame


def load_storage_policy_period(conn, policy_no: str) -> pd.DataFrame:
    """Read the storage policy rows for one policy no and tidy the column types."""
    query = (
        "SELECT policy_no, storage_ref, settlement_date, vessel_name, status_code, approved_flag "
        "FROM qnm.storage_policy WHERE policy_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(policy_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_storage_policy_period: %d rows', len(frame))
    return frame


def load_storage_policy_period_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the storage policy rows for one insured name and tidy the column types."""
    query = (
        "SELECT policy_no, storage_ref, settlement_date, vessel_name, status_code, approved_flag "
        "FROM qnm.storage_policy WHERE insured_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_storage_policy_period_2: %d rows', len(frame))
    return frame


def is_storage_policy_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage policy reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_policy_daily(conn, status_code: str) -> pd.DataFrame:
    """Read the storage policy rows for one status code and tidy the column types."""
    query = (
        "SELECT policy_no, storage_ref, settlement_date, vessel_name, status_code, approved_flag "
        "FROM qnm.storage_policy WHERE status_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_storage_policy_daily: %d rows', len(frame))
    return frame


def load_storage_policy_delta_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the storage policy rows for one insured name and tidy the column types."""
    query = (
        "SELECT policy_no, storage_ref, settlement_date, vessel_name, status_code, approved_flag "
        "FROM qnm.storage_policy WHERE insured_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_storage_policy_delta_2: %d rows', len(frame))
    return frame


