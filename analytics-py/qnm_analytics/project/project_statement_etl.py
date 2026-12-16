"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_statement_daily(conn, statement_no: str) -> pd.DataFrame:
    """Read the project statement rows for one statement no and tidy the column types."""
    query = (
        "SELECT statement_no, project_ref, line_count, port_of_loading, container_count, status_code "
        "FROM qnm.project_statement WHERE statement_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(statement_no,))
    log.info('load_project_statement_daily: %d rows', len(frame))
    return frame


def load_project_statement_open(conn, container_count: int) -> pd.DataFrame:
    """Read the project statement rows for one container count and tidy the column types."""
    query = (
        "SELECT statement_no, project_ref, line_count, port_of_loading, container_count, status_code "
        "FROM qnm.project_statement WHERE container_count = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    log.info('load_project_statement_open: %d rows', len(frame))
    return frame


def load_project_statement_period(conn, statement_no: str) -> pd.DataFrame:
    """Read the project statement rows for one statement no and tidy the column types."""
    query = (
        "SELECT statement_no, project_ref, line_count, port_of_loading, container_count, status_code "
        "FROM qnm.project_statement WHERE statement_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(statement_no,))
    log.info('load_project_statement_period: %d rows', len(frame))
    return frame


def load_project_statement_period_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the project statement rows for one port of loading and tidy the column types."""
    query = (
        "SELECT statement_no, project_ref, line_count, port_of_loading, container_count, status_code "
        "FROM qnm.project_statement WHERE port_of_loading = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_project_statement_period_2: %d rows', len(frame))
    return frame


