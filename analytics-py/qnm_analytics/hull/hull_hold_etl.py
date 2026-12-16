"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_hold_daily(conn, priority: int) -> pd.DataFrame:
    """Read the hull hold rows for one priority and tidy the column types."""
    query = (
        "SELECT hold_no, hull_ref, contact_email, settlement_date, remarks, surveyor_ref "
        "FROM qnm.hull_hold WHERE priority = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_hull_hold_daily: %d rows', len(frame))
    return frame


def load_hull_hold_period(conn, remarks: str) -> pd.DataFrame:
    """Read the hull hold rows for one remarks and tidy the column types."""
    query = (
        "SELECT hold_no, hull_ref, contact_email, settlement_date, remarks, surveyor_ref "
        "FROM qnm.hull_hold WHERE remarks = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_hull_hold_period: %d rows', len(frame))
    return frame


def load_hull_hold_open(conn, created_by: str) -> pd.DataFrame:
    """Read the hull hold rows for one created by and tidy the column types."""
    query = (
        "SELECT hold_no, hull_ref, contact_email, settlement_date, remarks, surveyor_ref "
        "FROM qnm.hull_hold WHERE created_by = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_hull_hold_open: %d rows', len(frame))
    return frame


def load_hull_hold_open_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the hull hold rows for one approved flag and tidy the column types."""
    query = (
        "SELECT hold_no, hull_ref, contact_email, settlement_date, remarks, surveyor_ref "
        "FROM qnm.hull_hold WHERE approved_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_hull_hold_open_2: %d rows', len(frame))
    return frame


