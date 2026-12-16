"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_rate_period(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the project rate rows for one net amount and tidy the column types."""
    query = (
        "SELECT rate_no, project_ref, port_of_loading, gross_weight_kg, voyage_ref, status_code "
        "FROM qnm.project_rate WHERE net_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_rate_period: %d rows', len(frame))
    return frame


def load_project_rate_daily(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the project rate rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT rate_no, project_ref, port_of_loading, gross_weight_kg, voyage_ref, status_code "
        "FROM qnm.project_rate WHERE cancelled_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_rate_daily: %d rows', len(frame))
    return frame


def load_project_rate_open(conn, project_ref: str) -> pd.DataFrame:
    """Read the project rate rows for one project ref and tidy the column types."""
    query = (
        "SELECT rate_no, project_ref, port_of_loading, gross_weight_kg, voyage_ref, status_code "
        "FROM qnm.project_rate WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_rate_open: %d rows', len(frame))
    return frame


def is_project_rate_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project rate validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_rate_period_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the project rate rows for one net amount and tidy the column types."""
    query = (
        "SELECT rate_no, project_ref, port_of_loading, gross_weight_kg, voyage_ref, status_code "
        "FROM qnm.project_rate WHERE net_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_rate_period_2: %d rows', len(frame))
    return frame


def load_project_rate_period_3(conn, project_ref: str) -> pd.DataFrame:
    """Read the project rate rows for one project ref and tidy the column types."""
    query = (
        "SELECT rate_no, project_ref, port_of_loading, gross_weight_kg, voyage_ref, status_code "
        "FROM qnm.project_rate WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_rate_period_3: %d rows', len(frame))
    return frame


