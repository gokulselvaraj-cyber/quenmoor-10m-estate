"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_lineslip_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project lineslip approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_lineslip_daily(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the project lineslip rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT lineslip_no, project_ref, cancelled_flag, quantity, voyage_ref, treaty_ref "
        "FROM qnm.project_lineslip WHERE port_of_discharge = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_project_lineslip_daily: %d rows', len(frame))
    return frame


def load_project_lineslip_daily_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the project lineslip rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT lineslip_no, project_ref, cancelled_flag, quantity, voyage_ref, treaty_ref "
        "FROM qnm.project_lineslip WHERE port_of_discharge = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_project_lineslip_daily_2: %d rows', len(frame))
    return frame


def is_project_lineslip_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project lineslip screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_lineslip_daily_3(conn, vessel_name: str) -> pd.DataFrame:
    """Read the project lineslip rows for one vessel name and tidy the column types."""
    query = (
        "SELECT lineslip_no, project_ref, cancelled_flag, quantity, voyage_ref, treaty_ref "
        "FROM qnm.project_lineslip WHERE vessel_name = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_project_lineslip_daily_3: %d rows', len(frame))
    return frame


def load_project_lineslip_period(conn, project_ref: str) -> pd.DataFrame:
    """Read the project lineslip rows for one project ref and tidy the column types."""
    query = (
        "SELECT lineslip_no, project_ref, cancelled_flag, quantity, voyage_ref, treaty_ref "
        "FROM qnm.project_lineslip WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    log.info('load_project_lineslip_period: %d rows', len(frame))
    return frame


def load_project_lineslip_period_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the project lineslip rows for one created ts and tidy the column types."""
    query = (
        "SELECT lineslip_no, project_ref, cancelled_flag, quantity, voyage_ref, treaty_ref "
        "FROM qnm.project_lineslip WHERE created_ts = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    log.info('load_project_lineslip_period_2: %d rows', len(frame))
    return frame


def is_project_lineslip_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project lineslip recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


