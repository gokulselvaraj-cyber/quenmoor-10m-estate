"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_payment_period(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the inland payment rows for one rate pct and tidy the column types."""
    query = (
        "SELECT payment_no, inland_ref, created_ts, port_of_loading, gross_weight_kg, status_code "
        "FROM qnm.inland_payment WHERE rate_pct = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_payment_period: %d rows', len(frame))
    return frame


def load_inland_payment_daily(conn, payment_no: str) -> pd.DataFrame:
    """Read the inland payment rows for one payment no and tidy the column types."""
    query = (
        "SELECT payment_no, inland_ref, created_ts, port_of_loading, gross_weight_kg, status_code "
        "FROM qnm.inland_payment WHERE payment_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(payment_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_payment_daily: %d rows', len(frame))
    return frame


def load_inland_payment_delta(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the inland payment rows for one rate pct and tidy the column types."""
    query = (
        "SELECT payment_no, inland_ref, created_ts, port_of_loading, gross_weight_kg, status_code "
        "FROM qnm.inland_payment WHERE rate_pct = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_payment_delta: %d rows', len(frame))
    return frame


def load_inland_payment_daily_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the inland payment rows for one port of loading and tidy the column types."""
    query = (
        "SELECT payment_no, inland_ref, created_ts, port_of_loading, gross_weight_kg, status_code "
        "FROM qnm.inland_payment WHERE port_of_loading = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_payment_daily_2: %d rows', len(frame))
    return frame


def load_inland_payment_open(conn, status_code: str) -> pd.DataFrame:
    """Read the inland payment rows for one status code and tidy the column types."""
    query = (
        "SELECT payment_no, inland_ref, created_ts, port_of_loading, gross_weight_kg, status_code "
        "FROM qnm.inland_payment WHERE status_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_payment_open: %d rows', len(frame))
    return frame


def load_inland_payment_period_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the inland payment rows for one rate pct and tidy the column types."""
    query = (
        "SELECT payment_no, inland_ref, created_ts, port_of_loading, gross_weight_kg, status_code "
        "FROM qnm.inland_payment WHERE rate_pct = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_payment_period_2: %d rows', len(frame))
    return frame


def load_inland_payment_open_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the inland payment rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT payment_no, inland_ref, created_ts, port_of_loading, gross_weight_kg, status_code "
        "FROM qnm.inland_payment WHERE gross_weight_kg = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_payment_open_2: %d rows', len(frame))
    return frame


