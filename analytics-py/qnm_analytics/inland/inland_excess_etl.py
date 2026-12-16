"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_excess_open(conn, container_count: int) -> pd.DataFrame:
    """Read the inland excess rows for one container count and tidy the column types."""
    query = (
        "SELECT excess_no, inland_ref, country_code, remarks, broker_ref, expiry_date "
        "FROM qnm.inland_excess WHERE container_count = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_excess_open: %d rows', len(frame))
    return frame


def load_inland_excess_daily(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the inland excess rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT excess_no, inland_ref, country_code, remarks, broker_ref, expiry_date "
        "FROM qnm.inland_excess WHERE deductible_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_excess_daily: %d rows', len(frame))
    return frame


def load_inland_excess_period(conn, container_count: int) -> pd.DataFrame:
    """Read the inland excess rows for one container count and tidy the column types."""
    query = (
        "SELECT excess_no, inland_ref, country_code, remarks, broker_ref, expiry_date "
        "FROM qnm.inland_excess WHERE container_count = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_excess_period: %d rows', len(frame))
    return frame


