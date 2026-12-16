"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_rate_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet rate loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_rate_daily(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the fleet rate rows for one updated ts and tidy the column types."""
    query = (
        "SELECT rate_no, fleet_ref, updated_ts, insured_name, deductible_amount, line_count "
        "FROM qnm.fleet_rate WHERE updated_ts = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_rate_daily: %d rows', len(frame))
    return frame


def load_fleet_rate_daily_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the fleet rate rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT rate_no, fleet_ref, updated_ts, insured_name, deductible_amount, line_count "
        "FROM qnm.fleet_rate WHERE gross_weight_kg = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_rate_daily_2: %d rows', len(frame))
    return frame


def load_fleet_rate_daily_3(conn, rate_no: str) -> pd.DataFrame:
    """Read the fleet rate rows for one rate no and tidy the column types."""
    query = (
        "SELECT rate_no, fleet_ref, updated_ts, insured_name, deductible_amount, line_count "
        "FROM qnm.fleet_rate WHERE rate_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_rate_daily_3: %d rows', len(frame))
    return frame


def load_fleet_rate_open(conn, rate_no: str) -> pd.DataFrame:
    """Read the fleet rate rows for one rate no and tidy the column types."""
    query = (
        "SELECT rate_no, fleet_ref, updated_ts, insured_name, deductible_amount, line_count "
        "FROM qnm.fleet_rate WHERE rate_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_fleet_rate_open: %d rows', len(frame))
    return frame


