"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_warranty_period(conn, status_code: str) -> pd.DataFrame:
    """Read the project warranty rows for one status code and tidy the column types."""
    query = (
        "SELECT warranty_no, project_ref, cancelled_flag, created_by, priority, reserve_amount "
        "FROM qnm.project_warranty WHERE status_code = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_project_warranty_period: %d rows', len(frame))
    return frame


def load_project_warranty_period_2(conn, project_ref: str) -> pd.DataFrame:
    """Read the project warranty rows for one project ref and tidy the column types."""
    query = (
        "SELECT warranty_no, project_ref, cancelled_flag, created_by, priority, reserve_amount "
        "FROM qnm.project_warranty WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_project_warranty_period_2: %d rows', len(frame))
    return frame


def load_project_warranty_daily(conn, warranty_no: str) -> pd.DataFrame:
    """Read the project warranty rows for one warranty no and tidy the column types."""
    query = (
        "SELECT warranty_no, project_ref, cancelled_flag, created_by, priority, reserve_amount "
        "FROM qnm.project_warranty WHERE warranty_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(warranty_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_project_warranty_daily: %d rows', len(frame))
    return frame


def load_project_warranty_delta(conn, warranty_no: str) -> pd.DataFrame:
    """Read the project warranty rows for one warranty no and tidy the column types."""
    query = (
        "SELECT warranty_no, project_ref, cancelled_flag, created_by, priority, reserve_amount "
        "FROM qnm.project_warranty WHERE warranty_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(warranty_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_project_warranty_delta: %d rows', len(frame))
    return frame


