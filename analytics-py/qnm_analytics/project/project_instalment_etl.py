"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_instalment_delta(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the project instalment rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT instalment_no, project_ref, expiry_date, treaty_ref, country_code, surveyor_ref "
        "FROM qnm.project_instalment WHERE port_of_discharge = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_instalment_delta: %d rows', len(frame))
    return frame


def load_project_instalment_open(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the project instalment rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT instalment_no, project_ref, expiry_date, treaty_ref, country_code, surveyor_ref "
        "FROM qnm.project_instalment WHERE port_of_discharge = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_instalment_open: %d rows', len(frame))
    return frame


def load_project_instalment_daily(conn, settlement_date: date) -> pd.DataFrame:
    """Read the project instalment rows for one settlement date and tidy the column types."""
    query = (
        "SELECT instalment_no, project_ref, expiry_date, treaty_ref, country_code, surveyor_ref "
        "FROM qnm.project_instalment WHERE settlement_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_instalment_daily: %d rows', len(frame))
    return frame


def load_project_instalment_delta_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the project instalment rows for one settlement date and tidy the column types."""
    query = (
        "SELECT instalment_no, project_ref, expiry_date, treaty_ref, country_code, surveyor_ref "
        "FROM qnm.project_instalment WHERE settlement_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_instalment_delta_2: %d rows', len(frame))
    return frame


def is_project_instalment_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project instalment recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_instalment_open_2(conn, instalment_no: str) -> pd.DataFrame:
    """Read the project instalment rows for one instalment no and tidy the column types."""
    query = (
        "SELECT instalment_no, project_ref, expiry_date, treaty_ref, country_code, surveyor_ref "
        "FROM qnm.project_instalment WHERE instalment_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(instalment_no,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_instalment_open_2: %d rows', len(frame))
    return frame


