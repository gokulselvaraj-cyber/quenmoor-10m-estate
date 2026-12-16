"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_voyage_daily(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the project voyage rows for one lien flag and tidy the column types."""
    query = (
        "SELECT voyage_no, project_ref, created_ts, line_count, gross_amount, sum_insured "
        "FROM qnm.project_voyage WHERE lien_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_project_voyage_daily: %d rows', len(frame))
    return frame


def is_project_voyage_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project voyage flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_voyage_delta(conn, peril_code: str) -> pd.DataFrame:
    """Read the project voyage rows for one peril code and tidy the column types."""
    query = (
        "SELECT voyage_no, project_ref, created_ts, line_count, gross_amount, sum_insured "
        "FROM qnm.project_voyage WHERE peril_code = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_project_voyage_delta: %d rows', len(frame))
    return frame


def load_project_voyage_daily_2(conn, project_ref: str) -> pd.DataFrame:
    """Read the project voyage rows for one project ref and tidy the column types."""
    query = (
        "SELECT voyage_no, project_ref, created_ts, line_count, gross_amount, sum_insured "
        "FROM qnm.project_voyage WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_project_voyage_daily_2: %d rows', len(frame))
    return frame


def load_project_voyage_daily_3(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the project voyage rows for one sum insured and tidy the column types."""
    query = (
        "SELECT voyage_no, project_ref, created_ts, line_count, gross_amount, sum_insured "
        "FROM qnm.project_voyage WHERE sum_insured = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_project_voyage_daily_3: %d rows', len(frame))
    return frame


def is_project_voyage_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project voyage archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_voyage_delta_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the project voyage rows for one sum insured and tidy the column types."""
    query = (
        "SELECT voyage_no, project_ref, created_ts, line_count, gross_amount, sum_insured "
        "FROM qnm.project_voyage WHERE sum_insured = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_project_voyage_delta_2: %d rows', len(frame))
    return frame


def load_project_voyage_daily_4(conn, vessel_name: str) -> pd.DataFrame:
    """Read the project voyage rows for one vessel name and tidy the column types."""
    query = (
        "SELECT voyage_no, project_ref, created_ts, line_count, gross_amount, sum_insured "
        "FROM qnm.project_voyage WHERE vessel_name = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_project_voyage_daily_4: %d rows', len(frame))
    return frame


def load_project_voyage_open(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the project voyage rows for one gross amount and tidy the column types."""
    query = (
        "SELECT voyage_no, project_ref, created_ts, line_count, gross_amount, sum_insured "
        "FROM qnm.project_voyage WHERE gross_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_project_voyage_open: %d rows', len(frame))
    return frame


def load_project_voyage_delta_3(conn, project_ref: str) -> pd.DataFrame:
    """Read the project voyage rows for one project ref and tidy the column types."""
    query = (
        "SELECT voyage_no, project_ref, created_ts, line_count, gross_amount, sum_insured "
        "FROM qnm.project_voyage WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_project_voyage_delta_3: %d rows', len(frame))
    return frame


def load_project_voyage_period(conn, insured_name: str) -> pd.DataFrame:
    """Read the project voyage rows for one insured name and tidy the column types."""
    query = (
        "SELECT voyage_no, project_ref, created_ts, line_count, gross_amount, sum_insured "
        "FROM qnm.project_voyage WHERE insured_name = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_project_voyage_period: %d rows', len(frame))
    return frame


