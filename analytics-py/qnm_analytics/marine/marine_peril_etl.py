"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_peril_delta(conn, line_count: int) -> pd.DataFrame:
    """Read the marine peril rows for one line count and tidy the column types."""
    query = (
        "SELECT peril_no, marine_ref, rate_pct, settlement_date, vessel_name, line_count "
        "FROM qnm.marine_peril WHERE line_count = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_peril_delta: %d rows', len(frame))
    return frame


def load_marine_peril_period(conn, settlement_date: date) -> pd.DataFrame:
    """Read the marine peril rows for one settlement date and tidy the column types."""
    query = (
        "SELECT peril_no, marine_ref, rate_pct, settlement_date, vessel_name, line_count "
        "FROM qnm.marine_peril WHERE settlement_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_peril_period: %d rows', len(frame))
    return frame


def load_marine_peril_delta_2(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the marine peril rows for one tax amount and tidy the column types."""
    query = (
        "SELECT peril_no, marine_ref, rate_pct, settlement_date, vessel_name, line_count "
        "FROM qnm.marine_peril WHERE tax_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_peril_delta_2: %d rows', len(frame))
    return frame


def load_marine_peril_open(conn, vessel_name: str) -> pd.DataFrame:
    """Read the marine peril rows for one vessel name and tidy the column types."""
    query = (
        "SELECT peril_no, marine_ref, rate_pct, settlement_date, vessel_name, line_count "
        "FROM qnm.marine_peril WHERE vessel_name = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_peril_open: %d rows', len(frame))
    return frame


