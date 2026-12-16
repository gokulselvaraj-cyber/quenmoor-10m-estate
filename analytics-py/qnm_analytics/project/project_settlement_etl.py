"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_settlement_delta(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the project settlement rows for one created ts and tidy the column types."""
    query = (
        "SELECT settlement_no, project_ref, surveyor_ref, sum_insured, created_ts, deductible_amount "
        "FROM qnm.project_settlement WHERE created_ts = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_project_settlement_delta: %d rows', len(frame))
    return frame


def load_project_settlement_daily(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the project settlement rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT settlement_no, project_ref, surveyor_ref, sum_insured, created_ts, deductible_amount "
        "FROM qnm.project_settlement WHERE surveyor_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_project_settlement_daily: %d rows', len(frame))
    return frame


def load_project_settlement_open(conn, currency_code: str) -> pd.DataFrame:
    """Read the project settlement rows for one currency code and tidy the column types."""
    query = (
        "SELECT settlement_no, project_ref, surveyor_ref, sum_insured, created_ts, deductible_amount "
        "FROM qnm.project_settlement WHERE currency_code = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_project_settlement_open: %d rows', len(frame))
    return frame


def is_project_settlement_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project settlement reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_settlement_open_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the project settlement rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT settlement_no, project_ref, surveyor_ref, sum_insured, created_ts, deductible_amount "
        "FROM qnm.project_settlement WHERE voyage_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_project_settlement_open_2: %d rows', len(frame))
    return frame


def load_project_settlement_delta_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the project settlement rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT settlement_no, project_ref, surveyor_ref, sum_insured, created_ts, deductible_amount "
        "FROM qnm.project_settlement WHERE deductible_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_project_settlement_delta_2: %d rows', len(frame))
    return frame


def load_project_settlement_daily_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the project settlement rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT settlement_no, project_ref, surveyor_ref, sum_insured, created_ts, deductible_amount "
        "FROM qnm.project_settlement WHERE gross_weight_kg = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_project_settlement_daily_2: %d rows', len(frame))
    return frame


def load_project_settlement_open_3(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the project settlement rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT settlement_no, project_ref, surveyor_ref, sum_insured, created_ts, deductible_amount "
        "FROM qnm.project_settlement WHERE voyage_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_project_settlement_open_3: %d rows', len(frame))
    return frame


