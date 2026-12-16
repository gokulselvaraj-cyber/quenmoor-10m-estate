"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_coverage_period(conn, coverage_no: str) -> pd.DataFrame:
    """Read the broker coverage rows for one coverage no and tidy the column types."""
    query = (
        "SELECT coverage_no, broker_ref, created_by, rate_pct, expiry_date, cargo_class "
        "FROM qnm.broker_coverage WHERE coverage_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(coverage_no,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_coverage_period: %d rows', len(frame))
    return frame


def load_broker_coverage_daily(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the broker coverage rows for one rate pct and tidy the column types."""
    query = (
        "SELECT coverage_no, broker_ref, created_by, rate_pct, expiry_date, cargo_class "
        "FROM qnm.broker_coverage WHERE rate_pct = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_coverage_daily: %d rows', len(frame))
    return frame


def load_broker_coverage_period_2(conn, created_by: str) -> pd.DataFrame:
    """Read the broker coverage rows for one created by and tidy the column types."""
    query = (
        "SELECT coverage_no, broker_ref, created_by, rate_pct, expiry_date, cargo_class "
        "FROM qnm.broker_coverage WHERE created_by = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_coverage_period_2: %d rows', len(frame))
    return frame


def load_broker_coverage_period_3(conn, quantity: int) -> pd.DataFrame:
    """Read the broker coverage rows for one quantity and tidy the column types."""
    query = (
        "SELECT coverage_no, broker_ref, created_by, rate_pct, expiry_date, cargo_class "
        "FROM qnm.broker_coverage WHERE quantity = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_broker_coverage_period_3: %d rows', len(frame))
    return frame


