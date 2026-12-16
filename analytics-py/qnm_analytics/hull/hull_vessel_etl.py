"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_vessel_delta(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the hull vessel rows for one rate pct and tidy the column types."""
    query = (
        "SELECT vessel_no, hull_ref, rate_pct, gross_weight_kg, created_by, cancelled_flag "
        "FROM qnm.hull_vessel WHERE rate_pct = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_hull_vessel_delta: %d rows', len(frame))
    return frame


def load_hull_vessel_open(conn, vessel_no: str) -> pd.DataFrame:
    """Read the hull vessel rows for one vessel no and tidy the column types."""
    query = (
        "SELECT vessel_no, hull_ref, rate_pct, gross_weight_kg, created_by, cancelled_flag "
        "FROM qnm.hull_vessel WHERE vessel_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_no,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_hull_vessel_open: %d rows', len(frame))
    return frame


def load_hull_vessel_delta_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the hull vessel rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT vessel_no, hull_ref, rate_pct, gross_weight_kg, created_by, cancelled_flag "
        "FROM qnm.hull_vessel WHERE cancelled_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_hull_vessel_delta_2: %d rows', len(frame))
    return frame


