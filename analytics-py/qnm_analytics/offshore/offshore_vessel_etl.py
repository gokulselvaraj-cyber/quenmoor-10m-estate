"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_offshore_vessel_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore vessel archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_vessel_open(conn, vessel_no: str) -> pd.DataFrame:
    """Read the offshore vessel rows for one vessel no and tidy the column types."""
    query = (
        "SELECT vessel_no, offshore_ref, created_by, approved_flag, settlement_date, peril_code "
        "FROM qnm.offshore_vessel WHERE vessel_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_vessel_open: %d rows', len(frame))
    return frame


def is_offshore_vessel_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore vessel archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_vessel_daily(conn, vessel_no: str) -> pd.DataFrame:
    """Read the offshore vessel rows for one vessel no and tidy the column types."""
    query = (
        "SELECT vessel_no, offshore_ref, created_by, approved_flag, settlement_date, peril_code "
        "FROM qnm.offshore_vessel WHERE vessel_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_vessel_daily: %d rows', len(frame))
    return frame


def load_offshore_vessel_delta(conn, peril_code: str) -> pd.DataFrame:
    """Read the offshore vessel rows for one peril code and tidy the column types."""
    query = (
        "SELECT vessel_no, offshore_ref, created_by, approved_flag, settlement_date, peril_code "
        "FROM qnm.offshore_vessel WHERE peril_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_vessel_delta: %d rows', len(frame))
    return frame


