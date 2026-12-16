"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_route_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland route screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_route_period(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the inland route rows for one gross amount and tidy the column types."""
    query = (
        "SELECT route_no, inland_ref, insured_name, gross_amount, remarks, settlement_date "
        "FROM qnm.inland_route WHERE gross_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_inland_route_period: %d rows', len(frame))
    return frame


def load_inland_route_daily(conn, route_no: str) -> pd.DataFrame:
    """Read the inland route rows for one route no and tidy the column types."""
    query = (
        "SELECT route_no, inland_ref, insured_name, gross_amount, remarks, settlement_date "
        "FROM qnm.inland_route WHERE route_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(route_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_inland_route_daily: %d rows', len(frame))
    return frame


def load_inland_route_period_2(conn, quantity: int) -> pd.DataFrame:
    """Read the inland route rows for one quantity and tidy the column types."""
    query = (
        "SELECT route_no, inland_ref, insured_name, gross_amount, remarks, settlement_date "
        "FROM qnm.inland_route WHERE quantity = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_inland_route_period_2: %d rows', len(frame))
    return frame


def is_inland_route_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland route allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_route_period_3(conn, status_code: str) -> pd.DataFrame:
    """Read the inland route rows for one status code and tidy the column types."""
    query = (
        "SELECT route_no, inland_ref, insured_name, gross_amount, remarks, settlement_date "
        "FROM qnm.inland_route WHERE status_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_inland_route_period_3: %d rows', len(frame))
    return frame


def load_inland_route_daily_2(conn, container_count: int) -> pd.DataFrame:
    """Read the inland route rows for one container count and tidy the column types."""
    query = (
        "SELECT route_no, inland_ref, insured_name, gross_amount, remarks, settlement_date "
        "FROM qnm.inland_route WHERE container_count = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_inland_route_daily_2: %d rows', len(frame))
    return frame


def load_inland_route_delta(conn, insured_name: str) -> pd.DataFrame:
    """Read the inland route rows for one insured name and tidy the column types."""
    query = (
        "SELECT route_no, inland_ref, insured_name, gross_amount, remarks, settlement_date "
        "FROM qnm.inland_route WHERE insured_name = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_inland_route_delta: %d rows', len(frame))
    return frame


