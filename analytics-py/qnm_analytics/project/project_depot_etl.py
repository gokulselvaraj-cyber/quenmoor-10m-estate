"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_depot_open(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the project depot rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT depot_no, project_ref, approved_flag, net_amount, reserve_amount, peril_code "
        "FROM qnm.project_depot WHERE voyage_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_project_depot_open: %d rows', len(frame))
    return frame


def load_project_depot_daily(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the project depot rows for one net amount and tidy the column types."""
    query = (
        "SELECT depot_no, project_ref, approved_flag, net_amount, reserve_amount, peril_code "
        "FROM qnm.project_depot WHERE net_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_project_depot_daily: %d rows', len(frame))
    return frame


def load_project_depot_daily_2(conn, depot_no: str) -> pd.DataFrame:
    """Read the project depot rows for one depot no and tidy the column types."""
    query = (
        "SELECT depot_no, project_ref, approved_flag, net_amount, reserve_amount, peril_code "
        "FROM qnm.project_depot WHERE depot_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(depot_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_project_depot_daily_2: %d rows', len(frame))
    return frame


def is_project_depot_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project depot enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_depot_period(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the project depot rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT depot_no, project_ref, approved_flag, net_amount, reserve_amount, peril_code "
        "FROM qnm.project_depot WHERE voyage_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_project_depot_period: %d rows', len(frame))
    return frame


def is_project_depot_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project depot re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_depot_daily_3(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the project depot rows for one gross amount and tidy the column types."""
    query = (
        "SELECT depot_no, project_ref, approved_flag, net_amount, reserve_amount, peril_code "
        "FROM qnm.project_depot WHERE gross_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_project_depot_daily_3: %d rows', len(frame))
    return frame


def is_project_depot_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project depot reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_depot_daily_4(conn, project_ref: str) -> pd.DataFrame:
    """Read the project depot rows for one project ref and tidy the column types."""
    query = (
        "SELECT depot_no, project_ref, approved_flag, net_amount, reserve_amount, peril_code "
        "FROM qnm.project_depot WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_project_depot_daily_4: %d rows', len(frame))
    return frame


def load_project_depot_period_2(conn, depot_no: str) -> pd.DataFrame:
    """Read the project depot rows for one depot no and tidy the column types."""
    query = (
        "SELECT depot_no, project_ref, approved_flag, net_amount, reserve_amount, peril_code "
        "FROM qnm.project_depot WHERE depot_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(depot_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_project_depot_period_2: %d rows', len(frame))
    return frame


