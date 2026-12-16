"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_storage_quote_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage quote reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_storage_quote_open(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the storage quote rows for one approved flag and tidy the column types."""
    query = (
        "SELECT quote_no, storage_ref, created_ts, surveyor_ref, approved_flag, broker_ref "
        "FROM qnm.storage_quote WHERE approved_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_quote_open: %d rows', len(frame))
    return frame


def load_storage_quote_daily(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the storage quote rows for one lien flag and tidy the column types."""
    query = (
        "SELECT quote_no, storage_ref, created_ts, surveyor_ref, approved_flag, broker_ref "
        "FROM qnm.storage_quote WHERE lien_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_quote_daily: %d rows', len(frame))
    return frame


def load_storage_quote_daily_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the storage quote rows for one lien flag and tidy the column types."""
    query = (
        "SELECT quote_no, storage_ref, created_ts, surveyor_ref, approved_flag, broker_ref "
        "FROM qnm.storage_quote WHERE lien_flag = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_storage_quote_daily_2: %d rows', len(frame))
    return frame


