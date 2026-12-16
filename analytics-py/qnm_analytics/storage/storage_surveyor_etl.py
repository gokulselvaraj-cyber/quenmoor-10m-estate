"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_surveyor_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage surveyor posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_storage_surveyor_delta(conn, surveyor_no: str) -> pd.DataFrame:
    """Read the storage surveyor rows for one surveyor no and tidy the column types."""
    query = (
        "SELECT surveyor_no, storage_ref, net_amount, approved_flag, reserve_amount, container_count "
        "FROM qnm.storage_surveyor WHERE surveyor_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_surveyor_delta: %d rows', len(frame))
    return frame


def is_storage_surveyor_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage surveyor archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_surveyor_open(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the storage surveyor rows for one updated ts and tidy the column types."""
    query = (
        "SELECT surveyor_no, storage_ref, net_amount, approved_flag, reserve_amount, container_count "
        "FROM qnm.storage_surveyor WHERE updated_ts = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_storage_surveyor_open: %d rows', len(frame))
    return frame


