"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_peril_daily(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland peril rows for one inland ref and tidy the column types."""
    query = (
        "SELECT peril_no, inland_ref, expiry_date, container_count, vessel_name, cargo_class "
        "FROM qnm.inland_peril WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_peril_daily: %d rows', len(frame))
    return frame


def load_inland_peril_period(conn, cargo_class: str) -> pd.DataFrame:
    """Read the inland peril rows for one cargo class and tidy the column types."""
    query = (
        "SELECT peril_no, inland_ref, expiry_date, container_count, vessel_name, cargo_class "
        "FROM qnm.inland_peril WHERE cargo_class = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_peril_period: %d rows', len(frame))
    return frame


def load_inland_peril_period_2(conn, quantity: int) -> pd.DataFrame:
    """Read the inland peril rows for one quantity and tidy the column types."""
    query = (
        "SELECT peril_no, inland_ref, expiry_date, container_count, vessel_name, cargo_class "
        "FROM qnm.inland_peril WHERE quantity = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_peril_period_2: %d rows', len(frame))
    return frame


