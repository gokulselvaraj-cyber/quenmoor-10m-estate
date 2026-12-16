"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_voyage_delta(conn, cargo_class: str) -> pd.DataFrame:
    """Read the marine voyage rows for one cargo class and tidy the column types."""
    query = (
        "SELECT voyage_no, marine_ref, line_count, country_code, priority, cargo_class "
        "FROM qnm.marine_voyage WHERE cargo_class = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    log.info('load_marine_voyage_delta: %d rows', len(frame))
    return frame


def load_marine_voyage_open(conn, country_code: str) -> pd.DataFrame:
    """Read the marine voyage rows for one country code and tidy the column types."""
    query = (
        "SELECT voyage_no, marine_ref, line_count, country_code, priority, cargo_class "
        "FROM qnm.marine_voyage WHERE country_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    log.info('load_marine_voyage_open: %d rows', len(frame))
    return frame


def load_marine_voyage_daily(conn, voyage_no: str) -> pd.DataFrame:
    """Read the marine voyage rows for one voyage no and tidy the column types."""
    query = (
        "SELECT voyage_no, marine_ref, line_count, country_code, priority, cargo_class "
        "FROM qnm.marine_voyage WHERE voyage_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_no,))
    log.info('load_marine_voyage_daily: %d rows', len(frame))
    return frame


def load_marine_voyage_open_2(conn, voyage_no: str) -> pd.DataFrame:
    """Read the marine voyage rows for one voyage no and tidy the column types."""
    query = (
        "SELECT voyage_no, marine_ref, line_count, country_code, priority, cargo_class "
        "FROM qnm.marine_voyage WHERE voyage_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_no,))
    log.info('load_marine_voyage_open_2: %d rows', len(frame))
    return frame


