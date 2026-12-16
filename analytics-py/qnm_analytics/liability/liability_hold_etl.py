"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_hold_period(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the liability hold rows for one lien flag and tidy the column types."""
    query = (
        "SELECT hold_no, liability_ref, lien_flag, priority, updated_ts, surveyor_ref "
        "FROM qnm.liability_hold WHERE lien_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_hold_period: %d rows', len(frame))
    return frame


def load_liability_hold_period_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the liability hold rows for one vessel name and tidy the column types."""
    query = (
        "SELECT hold_no, liability_ref, lien_flag, priority, updated_ts, surveyor_ref "
        "FROM qnm.liability_hold WHERE vessel_name = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_hold_period_2: %d rows', len(frame))
    return frame


def load_liability_hold_open(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability hold rows for one liability ref and tidy the column types."""
    query = (
        "SELECT hold_no, liability_ref, lien_flag, priority, updated_ts, surveyor_ref "
        "FROM qnm.liability_hold WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_hold_open: %d rows', len(frame))
    return frame


def load_liability_hold_open_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the liability hold rows for one vessel name and tidy the column types."""
    query = (
        "SELECT hold_no, liability_ref, lien_flag, priority, updated_ts, surveyor_ref "
        "FROM qnm.liability_hold WHERE vessel_name = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_hold_open_2: %d rows', len(frame))
    return frame


def load_liability_hold_open_3(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability hold rows for one liability ref and tidy the column types."""
    query = (
        "SELECT hold_no, liability_ref, lien_flag, priority, updated_ts, surveyor_ref "
        "FROM qnm.liability_hold WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_hold_open_3: %d rows', len(frame))
    return frame


def load_liability_hold_delta(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the liability hold rows for one lien flag and tidy the column types."""
    query = (
        "SELECT hold_no, liability_ref, lien_flag, priority, updated_ts, surveyor_ref "
        "FROM qnm.liability_hold WHERE lien_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_hold_delta: %d rows', len(frame))
    return frame


def is_liability_hold_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability hold reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_hold_period_3(conn, vessel_name: str) -> pd.DataFrame:
    """Read the liability hold rows for one vessel name and tidy the column types."""
    query = (
        "SELECT hold_no, liability_ref, lien_flag, priority, updated_ts, surveyor_ref "
        "FROM qnm.liability_hold WHERE vessel_name = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_hold_period_3: %d rows', len(frame))
    return frame


def load_liability_hold_daily(conn, priority: int) -> pd.DataFrame:
    """Read the liability hold rows for one priority and tidy the column types."""
    query = (
        "SELECT hold_no, liability_ref, lien_flag, priority, updated_ts, surveyor_ref "
        "FROM qnm.liability_hold WHERE priority = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_liability_hold_daily: %d rows', len(frame))
    return frame


