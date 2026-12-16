"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_instalment_delta(conn, status_code: str) -> pd.DataFrame:
    """Read the reinsurance instalment rows for one status code and tidy the column types."""
    query = (
        "SELECT instalment_no, reinsurance_ref, container_count, deductible_amount, lien_flag, tax_amount "
        "FROM qnm.reinsurance_instalment WHERE status_code = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_instalment_delta: %d rows', len(frame))
    return frame


def load_reinsurance_instalment_open(conn, status_code: str) -> pd.DataFrame:
    """Read the reinsurance instalment rows for one status code and tidy the column types."""
    query = (
        "SELECT instalment_no, reinsurance_ref, container_count, deductible_amount, lien_flag, tax_amount "
        "FROM qnm.reinsurance_instalment WHERE status_code = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_instalment_open: %d rows', len(frame))
    return frame


def load_reinsurance_instalment_delta_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the reinsurance instalment rows for one contact email and tidy the column types."""
    query = (
        "SELECT instalment_no, reinsurance_ref, container_count, deductible_amount, lien_flag, tax_amount "
        "FROM qnm.reinsurance_instalment WHERE contact_email = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_instalment_delta_2: %d rows', len(frame))
    return frame


def load_reinsurance_instalment_delta_3(conn, container_count: int) -> pd.DataFrame:
    """Read the reinsurance instalment rows for one container count and tidy the column types."""
    query = (
        "SELECT instalment_no, reinsurance_ref, container_count, deductible_amount, lien_flag, tax_amount "
        "FROM qnm.reinsurance_instalment WHERE container_count = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_instalment_delta_3: %d rows', len(frame))
    return frame


def load_reinsurance_instalment_open_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the reinsurance instalment rows for one contact email and tidy the column types."""
    query = (
        "SELECT instalment_no, reinsurance_ref, container_count, deductible_amount, lien_flag, tax_amount "
        "FROM qnm.reinsurance_instalment WHERE contact_email = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_instalment_open_2: %d rows', len(frame))
    return frame


def is_reinsurance_instalment_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance instalment validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_instalment_daily(conn, created_by: str) -> pd.DataFrame:
    """Read the reinsurance instalment rows for one created by and tidy the column types."""
    query = (
        "SELECT instalment_no, reinsurance_ref, container_count, deductible_amount, lien_flag, tax_amount "
        "FROM qnm.reinsurance_instalment WHERE created_by = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_instalment_daily: %d rows', len(frame))
    return frame


def load_reinsurance_instalment_open_3(conn, created_by: str) -> pd.DataFrame:
    """Read the reinsurance instalment rows for one created by and tidy the column types."""
    query = (
        "SELECT instalment_no, reinsurance_ref, container_count, deductible_amount, lien_flag, tax_amount "
        "FROM qnm.reinsurance_instalment WHERE created_by = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_instalment_open_3: %d rows', len(frame))
    return frame


def load_reinsurance_instalment_delta_4(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the reinsurance instalment rows for one lien flag and tidy the column types."""
    query = (
        "SELECT instalment_no, reinsurance_ref, container_count, deductible_amount, lien_flag, tax_amount "
        "FROM qnm.reinsurance_instalment WHERE lien_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_instalment_delta_4: %d rows', len(frame))
    return frame


def load_reinsurance_instalment_open_4(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the reinsurance instalment rows for one lien flag and tidy the column types."""
    query = (
        "SELECT instalment_no, reinsurance_ref, container_count, deductible_amount, lien_flag, tax_amount "
        "FROM qnm.reinsurance_instalment WHERE lien_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_instalment_open_4: %d rows', len(frame))
    return frame


