"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_incident_daily(conn, priority: int) -> pd.DataFrame:
    """Read the project incident rows for one priority and tidy the column types."""
    query = (
        "SELECT incident_no, project_ref, rate_pct, broker_ref, line_count, lien_flag "
        "FROM qnm.project_incident WHERE priority = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_project_incident_daily: %d rows', len(frame))
    return frame


def load_project_incident_daily_2(conn, line_count: int) -> pd.DataFrame:
    """Read the project incident rows for one line count and tidy the column types."""
    query = (
        "SELECT incident_no, project_ref, rate_pct, broker_ref, line_count, lien_flag "
        "FROM qnm.project_incident WHERE line_count = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_project_incident_daily_2: %d rows', len(frame))
    return frame


def load_project_incident_delta(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the project incident rows for one lien flag and tidy the column types."""
    query = (
        "SELECT incident_no, project_ref, rate_pct, broker_ref, line_count, lien_flag "
        "FROM qnm.project_incident WHERE lien_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_project_incident_delta: %d rows', len(frame))
    return frame


def is_project_incident_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project incident screens for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_incident_period(conn, container_count: int) -> pd.DataFrame:
    """Read the project incident rows for one container count and tidy the column types."""
    query = (
        "SELECT incident_no, project_ref, rate_pct, broker_ref, line_count, lien_flag "
        "FROM qnm.project_incident WHERE container_count = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_project_incident_period: %d rows', len(frame))
    return frame


def load_project_incident_daily_3(conn, priority: int) -> pd.DataFrame:
    """Read the project incident rows for one priority and tidy the column types."""
    query = (
        "SELECT incident_no, project_ref, rate_pct, broker_ref, line_count, lien_flag "
        "FROM qnm.project_incident WHERE priority = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_project_incident_daily_3: %d rows', len(frame))
    return frame


def load_project_incident_period_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the project incident rows for one vessel name and tidy the column types."""
    query = (
        "SELECT incident_no, project_ref, rate_pct, broker_ref, line_count, lien_flag "
        "FROM qnm.project_incident WHERE vessel_name = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_project_incident_period_2: %d rows', len(frame))
    return frame


def is_project_incident_within_appetite_12(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project incident recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_incident_period_3(conn, peril_code: str) -> pd.DataFrame:
    """Read the project incident rows for one peril code and tidy the column types."""
    query = (
        "SELECT incident_no, project_ref, rate_pct, broker_ref, line_count, lien_flag "
        "FROM qnm.project_incident WHERE peril_code = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_project_incident_period_3: %d rows', len(frame))
    return frame


def load_project_incident_delta_2(conn, container_count: int) -> pd.DataFrame:
    """Read the project incident rows for one container count and tidy the column types."""
    query = (
        "SELECT incident_no, project_ref, rate_pct, broker_ref, line_count, lien_flag "
        "FROM qnm.project_incident WHERE container_count = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_project_incident_delta_2: %d rows', len(frame))
    return frame


def load_project_incident_daily_4(conn, vessel_name: str) -> pd.DataFrame:
    """Read the project incident rows for one vessel name and tidy the column types."""
    query = (
        "SELECT incident_no, project_ref, rate_pct, broker_ref, line_count, lien_flag "
        "FROM qnm.project_incident WHERE vessel_name = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_project_incident_daily_4: %d rows', len(frame))
    return frame


