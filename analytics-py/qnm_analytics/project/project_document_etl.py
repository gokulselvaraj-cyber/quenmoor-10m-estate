"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_document_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project document reconciles when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_document_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project document validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_document_daily(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the project document rows for one sum insured and tidy the column types."""
    query = (
        "SELECT document_no, project_ref, updated_ts, sum_insured, created_by, port_of_discharge "
        "FROM qnm.project_document WHERE sum_insured = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_project_document_daily: %d rows', len(frame))
    return frame


def load_project_document_delta(conn, insured_name: str) -> pd.DataFrame:
    """Read the project document rows for one insured name and tidy the column types."""
    query = (
        "SELECT document_no, project_ref, updated_ts, sum_insured, created_by, port_of_discharge "
        "FROM qnm.project_document WHERE insured_name = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_project_document_delta: %d rows', len(frame))
    return frame


def is_project_document_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project document reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_document_daily_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the project document rows for one broker ref and tidy the column types."""
    query = (
        "SELECT document_no, project_ref, updated_ts, sum_insured, created_by, port_of_discharge "
        "FROM qnm.project_document WHERE broker_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_project_document_daily_2: %d rows', len(frame))
    return frame


def load_project_document_delta_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the project document rows for one insured name and tidy the column types."""
    query = (
        "SELECT document_no, project_ref, updated_ts, sum_insured, created_by, port_of_discharge "
        "FROM qnm.project_document WHERE insured_name = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_project_document_delta_2: %d rows', len(frame))
    return frame


def load_project_document_open(conn, document_no: str) -> pd.DataFrame:
    """Read the project document rows for one document no and tidy the column types."""
    query = (
        "SELECT document_no, project_ref, updated_ts, sum_insured, created_by, port_of_discharge "
        "FROM qnm.project_document WHERE document_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(document_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_project_document_open: %d rows', len(frame))
    return frame


