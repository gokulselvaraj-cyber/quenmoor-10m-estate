"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_peril_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project peril enriches once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_peril_period(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the project peril rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT peril_no, project_ref, settlement_date, currency_code, gross_weight_kg, vessel_name "
        "FROM qnm.project_peril WHERE gross_weight_kg = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_peril_period: %d rows', len(frame))
    return frame


def load_project_peril_daily(conn, vessel_name: str) -> pd.DataFrame:
    """Read the project peril rows for one vessel name and tidy the column types."""
    query = (
        "SELECT peril_no, project_ref, settlement_date, currency_code, gross_weight_kg, vessel_name "
        "FROM qnm.project_peril WHERE vessel_name = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_peril_daily: %d rows', len(frame))
    return frame


def load_project_peril_period_2(conn, peril_no: str) -> pd.DataFrame:
    """Read the project peril rows for one peril no and tidy the column types."""
    query = (
        "SELECT peril_no, project_ref, settlement_date, currency_code, gross_weight_kg, vessel_name "
        "FROM qnm.project_peril WHERE peril_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_peril_period_2: %d rows', len(frame))
    return frame


def load_project_peril_period_3(conn, currency_code: str) -> pd.DataFrame:
    """Read the project peril rows for one currency code and tidy the column types."""
    query = (
        "SELECT peril_no, project_ref, settlement_date, currency_code, gross_weight_kg, vessel_name "
        "FROM qnm.project_peril WHERE currency_code = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_peril_period_3: %d rows', len(frame))
    return frame


def load_project_peril_daily_2(conn, container_count: int) -> pd.DataFrame:
    """Read the project peril rows for one container count and tidy the column types."""
    query = (
        "SELECT peril_no, project_ref, settlement_date, currency_code, gross_weight_kg, vessel_name "
        "FROM qnm.project_peril WHERE container_count = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_peril_daily_2: %d rows', len(frame))
    return frame


