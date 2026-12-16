"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_exclusion_open(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the liability exclusion rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT exclusion_no, liability_ref, rate_pct, cancelled_flag, updated_ts, settlement_date "
        "FROM qnm.liability_exclusion WHERE treaty_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_liability_exclusion_open: %d rows', len(frame))
    return frame


def load_liability_exclusion_period(conn, line_count: int) -> pd.DataFrame:
    """Read the liability exclusion rows for one line count and tidy the column types."""
    query = (
        "SELECT exclusion_no, liability_ref, rate_pct, cancelled_flag, updated_ts, settlement_date "
        "FROM qnm.liability_exclusion WHERE line_count = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_liability_exclusion_period: %d rows', len(frame))
    return frame


def is_liability_exclusion_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability exclusion archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_exclusion_delta(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the liability exclusion rows for one port of loading and tidy the column types."""
    query = (
        "SELECT exclusion_no, liability_ref, rate_pct, cancelled_flag, updated_ts, settlement_date "
        "FROM qnm.liability_exclusion WHERE port_of_loading = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_liability_exclusion_delta: %d rows', len(frame))
    return frame


def load_liability_exclusion_period_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the liability exclusion rows for one rate pct and tidy the column types."""
    query = (
        "SELECT exclusion_no, liability_ref, rate_pct, cancelled_flag, updated_ts, settlement_date "
        "FROM qnm.liability_exclusion WHERE rate_pct = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_liability_exclusion_period_2: %d rows', len(frame))
    return frame


def load_liability_exclusion_delta_2(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability exclusion rows for one liability ref and tidy the column types."""
    query = (
        "SELECT exclusion_no, liability_ref, rate_pct, cancelled_flag, updated_ts, settlement_date "
        "FROM qnm.liability_exclusion WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_liability_exclusion_delta_2: %d rows', len(frame))
    return frame


