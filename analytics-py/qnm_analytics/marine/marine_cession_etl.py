"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_cession_delta(conn, line_count: int) -> pd.DataFrame:
    """Read the marine cession rows for one line count and tidy the column types."""
    query = (
        "SELECT cession_no, marine_ref, line_count, created_by, container_count, rate_pct "
        "FROM qnm.marine_cession WHERE line_count = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_cession_delta: %d rows', len(frame))
    return frame


def load_marine_cession_delta_2(conn, container_count: int) -> pd.DataFrame:
    """Read the marine cession rows for one container count and tidy the column types."""
    query = (
        "SELECT cession_no, marine_ref, line_count, created_by, container_count, rate_pct "
        "FROM qnm.marine_cession WHERE container_count = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_cession_delta_2: %d rows', len(frame))
    return frame


def load_marine_cession_open(conn, cession_no: str) -> pd.DataFrame:
    """Read the marine cession rows for one cession no and tidy the column types."""
    query = (
        "SELECT cession_no, marine_ref, line_count, created_by, container_count, rate_pct "
        "FROM qnm.marine_cession WHERE cession_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(cession_no,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_cession_open: %d rows', len(frame))
    return frame


def load_marine_cession_delta_3(conn, peril_code: str) -> pd.DataFrame:
    """Read the marine cession rows for one peril code and tidy the column types."""
    query = (
        "SELECT cession_no, marine_ref, line_count, created_by, container_count, rate_pct "
        "FROM qnm.marine_cession WHERE peril_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_cession_delta_3: %d rows', len(frame))
    return frame


