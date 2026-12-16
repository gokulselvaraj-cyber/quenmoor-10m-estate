"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_rate_period(conn, rate_no: str) -> pd.DataFrame:
    """Read the offshore rate rows for one rate no and tidy the column types."""
    query = (
        "SELECT rate_no, offshore_ref, container_count, surveyor_ref, priority, vessel_name "
        "FROM qnm.offshore_rate WHERE rate_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_no,))
    log.info('load_offshore_rate_period: %d rows', len(frame))
    return frame


def load_offshore_rate_delta(conn, vessel_name: str) -> pd.DataFrame:
    """Read the offshore rate rows for one vessel name and tidy the column types."""
    query = (
        "SELECT rate_no, offshore_ref, container_count, surveyor_ref, priority, vessel_name "
        "FROM qnm.offshore_rate WHERE vessel_name = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_offshore_rate_delta: %d rows', len(frame))
    return frame


def load_offshore_rate_open(conn, vessel_name: str) -> pd.DataFrame:
    """Read the offshore rate rows for one vessel name and tidy the column types."""
    query = (
        "SELECT rate_no, offshore_ref, container_count, surveyor_ref, priority, vessel_name "
        "FROM qnm.offshore_rate WHERE vessel_name = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_offshore_rate_open: %d rows', len(frame))
    return frame


def load_offshore_rate_daily(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the offshore rate rows for one port of loading and tidy the column types."""
    query = (
        "SELECT rate_no, offshore_ref, container_count, surveyor_ref, priority, vessel_name "
        "FROM qnm.offshore_rate WHERE port_of_loading = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_offshore_rate_daily: %d rows', len(frame))
    return frame


def is_offshore_rate_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore rate recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_rate_delta_2(conn, priority: int) -> pd.DataFrame:
    """Read the offshore rate rows for one priority and tidy the column types."""
    query = (
        "SELECT rate_no, offshore_ref, container_count, surveyor_ref, priority, vessel_name "
        "FROM qnm.offshore_rate WHERE priority = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_offshore_rate_delta_2: %d rows', len(frame))
    return frame


