"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_hold_delta(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the project hold rows for one approved flag and tidy the column types."""
    query = (
        "SELECT hold_no, project_ref, settlement_date, priority, line_count, approved_flag "
        "FROM qnm.project_hold WHERE approved_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_project_hold_delta: %d rows', len(frame))
    return frame


def load_project_hold_period(conn, vessel_name: str) -> pd.DataFrame:
    """Read the project hold rows for one vessel name and tidy the column types."""
    query = (
        "SELECT hold_no, project_ref, settlement_date, priority, line_count, approved_flag "
        "FROM qnm.project_hold WHERE vessel_name = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_project_hold_period: %d rows', len(frame))
    return frame


def load_project_hold_open(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the project hold rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT hold_no, project_ref, settlement_date, priority, line_count, approved_flag "
        "FROM qnm.project_hold WHERE gross_weight_kg = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_project_hold_open: %d rows', len(frame))
    return frame


def load_project_hold_daily(conn, insured_name: str) -> pd.DataFrame:
    """Read the project hold rows for one insured name and tidy the column types."""
    query = (
        "SELECT hold_no, project_ref, settlement_date, priority, line_count, approved_flag "
        "FROM qnm.project_hold WHERE insured_name = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_project_hold_daily: %d rows', len(frame))
    return frame


def load_project_hold_daily_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the project hold rows for one settlement date and tidy the column types."""
    query = (
        "SELECT hold_no, project_ref, settlement_date, priority, line_count, approved_flag "
        "FROM qnm.project_hold WHERE settlement_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_project_hold_daily_2: %d rows', len(frame))
    return frame


def load_project_hold_delta_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the project hold rows for one vessel name and tidy the column types."""
    query = (
        "SELECT hold_no, project_ref, settlement_date, priority, line_count, approved_flag "
        "FROM qnm.project_hold WHERE vessel_name = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_project_hold_delta_2: %d rows', len(frame))
    return frame


def load_project_hold_open_2(conn, priority: int) -> pd.DataFrame:
    """Read the project hold rows for one priority and tidy the column types."""
    query = (
        "SELECT hold_no, project_ref, settlement_date, priority, line_count, approved_flag "
        "FROM qnm.project_hold WHERE priority = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_project_hold_open_2: %d rows', len(frame))
    return frame


def load_project_hold_daily_3(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the project hold rows for one rate pct and tidy the column types."""
    query = (
        "SELECT hold_no, project_ref, settlement_date, priority, line_count, approved_flag "
        "FROM qnm.project_hold WHERE rate_pct = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_project_hold_daily_3: %d rows', len(frame))
    return frame


def load_project_hold_period_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the project hold rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT hold_no, project_ref, settlement_date, priority, line_count, approved_flag "
        "FROM qnm.project_hold WHERE gross_weight_kg = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_project_hold_period_2: %d rows', len(frame))
    return frame


def load_project_hold_period_3(conn, settlement_date: date) -> pd.DataFrame:
    """Read the project hold rows for one settlement date and tidy the column types."""
    query = (
        "SELECT hold_no, project_ref, settlement_date, priority, line_count, approved_flag "
        "FROM qnm.project_hold WHERE settlement_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_project_hold_period_3: %d rows', len(frame))
    return frame


