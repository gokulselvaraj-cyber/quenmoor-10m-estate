"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_binder_open(conn, line_count: int) -> pd.DataFrame:
    """Read the cargo binder rows for one line count and tidy the column types."""
    query = (
        "SELECT binder_no, cargo_ref, container_count, status_code, contact_email, remarks "
        "FROM qnm.cargo_binder WHERE line_count = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_cargo_binder_open: %d rows', len(frame))
    return frame


def load_cargo_binder_open_2(conn, line_count: int) -> pd.DataFrame:
    """Read the cargo binder rows for one line count and tidy the column types."""
    query = (
        "SELECT binder_no, cargo_ref, container_count, status_code, contact_email, remarks "
        "FROM qnm.cargo_binder WHERE line_count = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_cargo_binder_open_2: %d rows', len(frame))
    return frame


def load_cargo_binder_period(conn, status_code: str) -> pd.DataFrame:
    """Read the cargo binder rows for one status code and tidy the column types."""
    query = (
        "SELECT binder_no, cargo_ref, container_count, status_code, contact_email, remarks "
        "FROM qnm.cargo_binder WHERE status_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_cargo_binder_period: %d rows', len(frame))
    return frame


def load_cargo_binder_period_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the cargo binder rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT binder_no, cargo_ref, container_count, status_code, contact_email, remarks "
        "FROM qnm.cargo_binder WHERE port_of_discharge = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    log.info('load_cargo_binder_period_2: %d rows', len(frame))
    return frame


def load_cargo_binder_open_3(conn, status_code: str) -> pd.DataFrame:
    """Read the cargo binder rows for one status code and tidy the column types."""
    query = (
        "SELECT binder_no, cargo_ref, container_count, status_code, contact_email, remarks "
        "FROM qnm.cargo_binder WHERE status_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_cargo_binder_open_3: %d rows', len(frame))
    return frame


