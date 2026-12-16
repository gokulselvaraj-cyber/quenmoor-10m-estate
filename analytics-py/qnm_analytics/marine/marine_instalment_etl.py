"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_instalment_daily(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the marine instalment rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT instalment_no, marine_ref, cancelled_flag, surveyor_ref, expiry_date, broker_ref "
        "FROM qnm.marine_instalment WHERE treaty_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_instalment_daily: %d rows', len(frame))
    return frame


def load_marine_instalment_open(conn, expiry_date: date) -> pd.DataFrame:
    """Read the marine instalment rows for one expiry date and tidy the column types."""
    query = (
        "SELECT instalment_no, marine_ref, cancelled_flag, surveyor_ref, expiry_date, broker_ref "
        "FROM qnm.marine_instalment WHERE expiry_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_instalment_open: %d rows', len(frame))
    return frame


def load_marine_instalment_delta(conn, expiry_date: date) -> pd.DataFrame:
    """Read the marine instalment rows for one expiry date and tidy the column types."""
    query = (
        "SELECT instalment_no, marine_ref, cancelled_flag, surveyor_ref, expiry_date, broker_ref "
        "FROM qnm.marine_instalment WHERE expiry_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_instalment_delta: %d rows', len(frame))
    return frame


def load_marine_instalment_delta_2(conn, priority: int) -> pd.DataFrame:
    """Read the marine instalment rows for one priority and tidy the column types."""
    query = (
        "SELECT instalment_no, marine_ref, cancelled_flag, surveyor_ref, expiry_date, broker_ref "
        "FROM qnm.marine_instalment WHERE priority = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_instalment_delta_2: %d rows', len(frame))
    return frame


