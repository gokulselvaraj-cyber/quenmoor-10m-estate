"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_exclusion_daily(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the project exclusion rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT exclusion_no, project_ref, line_count, treaty_ref, port_of_discharge, effective_date "
        "FROM qnm.project_exclusion WHERE port_of_discharge = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_exclusion_daily: %d rows', len(frame))
    return frame


def load_project_exclusion_delta(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the project exclusion rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT exclusion_no, project_ref, line_count, treaty_ref, port_of_discharge, effective_date "
        "FROM qnm.project_exclusion WHERE port_of_discharge = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_exclusion_delta: %d rows', len(frame))
    return frame


def load_project_exclusion_daily_2(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the project exclusion rows for one tax amount and tidy the column types."""
    query = (
        "SELECT exclusion_no, project_ref, line_count, treaty_ref, port_of_discharge, effective_date "
        "FROM qnm.project_exclusion WHERE tax_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_exclusion_daily_2: %d rows', len(frame))
    return frame


def load_project_exclusion_period(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the project exclusion rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT exclusion_no, project_ref, line_count, treaty_ref, port_of_discharge, effective_date "
        "FROM qnm.project_exclusion WHERE treaty_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_exclusion_period: %d rows', len(frame))
    return frame


def load_project_exclusion_period_2(conn, line_count: int) -> pd.DataFrame:
    """Read the project exclusion rows for one line count and tidy the column types."""
    query = (
        "SELECT exclusion_no, project_ref, line_count, treaty_ref, port_of_discharge, effective_date "
        "FROM qnm.project_exclusion WHERE line_count = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_exclusion_period_2: %d rows', len(frame))
    return frame


def load_project_exclusion_period_3(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the project exclusion rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT exclusion_no, project_ref, line_count, treaty_ref, port_of_discharge, effective_date "
        "FROM qnm.project_exclusion WHERE port_of_discharge = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_exclusion_period_3: %d rows', len(frame))
    return frame


def load_project_exclusion_period_4(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the project exclusion rows for one tax amount and tidy the column types."""
    query = (
        "SELECT exclusion_no, project_ref, line_count, treaty_ref, port_of_discharge, effective_date "
        "FROM qnm.project_exclusion WHERE tax_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_exclusion_period_4: %d rows', len(frame))
    return frame


def load_project_exclusion_open(conn, line_count: int) -> pd.DataFrame:
    """Read the project exclusion rows for one line count and tidy the column types."""
    query = (
        "SELECT exclusion_no, project_ref, line_count, treaty_ref, port_of_discharge, effective_date "
        "FROM qnm.project_exclusion WHERE line_count = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_exclusion_open: %d rows', len(frame))
    return frame


