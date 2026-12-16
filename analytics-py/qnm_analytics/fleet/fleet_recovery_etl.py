"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_recovery_open(conn, settlement_date: date) -> pd.DataFrame:
    """Read the fleet recovery rows for one settlement date and tidy the column types."""
    query = (
        "SELECT recovery_no, fleet_ref, line_count, created_ts, rate_pct, broker_ref "
        "FROM qnm.fleet_recovery WHERE settlement_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_fleet_recovery_open: %d rows', len(frame))
    return frame


def load_fleet_recovery_period(conn, country_code: str) -> pd.DataFrame:
    """Read the fleet recovery rows for one country code and tidy the column types."""
    query = (
        "SELECT recovery_no, fleet_ref, line_count, created_ts, rate_pct, broker_ref "
        "FROM qnm.fleet_recovery WHERE country_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_fleet_recovery_period: %d rows', len(frame))
    return frame


def load_fleet_recovery_open_2(conn, line_count: int) -> pd.DataFrame:
    """Read the fleet recovery rows for one line count and tidy the column types."""
    query = (
        "SELECT recovery_no, fleet_ref, line_count, created_ts, rate_pct, broker_ref "
        "FROM qnm.fleet_recovery WHERE line_count = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_fleet_recovery_open_2: %d rows', len(frame))
    return frame


