"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_accumulation_open(conn, container_count: int) -> pd.DataFrame:
    """Read the reinsurance accumulation rows for one container count and tidy the column types."""
    query = (
        "SELECT accumulation_no, reinsurance_ref, country_code, treaty_ref, rate_pct, remarks "
        "FROM qnm.reinsurance_accumulation WHERE container_count = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_reinsurance_accumulation_open: %d rows', len(frame))
    return frame


def load_reinsurance_accumulation_open_2(conn, container_count: int) -> pd.DataFrame:
    """Read the reinsurance accumulation rows for one container count and tidy the column types."""
    query = (
        "SELECT accumulation_no, reinsurance_ref, country_code, treaty_ref, rate_pct, remarks "
        "FROM qnm.reinsurance_accumulation WHERE container_count = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_reinsurance_accumulation_open_2: %d rows', len(frame))
    return frame


def load_reinsurance_accumulation_delta(conn, container_count: int) -> pd.DataFrame:
    """Read the reinsurance accumulation rows for one container count and tidy the column types."""
    query = (
        "SELECT accumulation_no, reinsurance_ref, country_code, treaty_ref, rate_pct, remarks "
        "FROM qnm.reinsurance_accumulation WHERE container_count = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_reinsurance_accumulation_delta: %d rows', len(frame))
    return frame


def load_reinsurance_accumulation_period(conn, status_code: str) -> pd.DataFrame:
    """Read the reinsurance accumulation rows for one status code and tidy the column types."""
    query = (
        "SELECT accumulation_no, reinsurance_ref, country_code, treaty_ref, rate_pct, remarks "
        "FROM qnm.reinsurance_accumulation WHERE status_code = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_reinsurance_accumulation_period: %d rows', len(frame))
    return frame


def load_reinsurance_accumulation_daily(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the reinsurance accumulation rows for one created ts and tidy the column types."""
    query = (
        "SELECT accumulation_no, reinsurance_ref, country_code, treaty_ref, rate_pct, remarks "
        "FROM qnm.reinsurance_accumulation WHERE created_ts = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_reinsurance_accumulation_daily: %d rows', len(frame))
    return frame


def load_reinsurance_accumulation_delta_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the reinsurance accumulation rows for one rate pct and tidy the column types."""
    query = (
        "SELECT accumulation_no, reinsurance_ref, country_code, treaty_ref, rate_pct, remarks "
        "FROM qnm.reinsurance_accumulation WHERE rate_pct = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_reinsurance_accumulation_delta_2: %d rows', len(frame))
    return frame


