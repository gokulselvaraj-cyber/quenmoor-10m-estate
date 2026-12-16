"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_deductible_open(conn, effective_date: date) -> pd.DataFrame:
    """Read the inland deductible rows for one effective date and tidy the column types."""
    query = (
        "SELECT deductible_no, inland_ref, expiry_date, approved_flag, voyage_ref, gross_weight_kg "
        "FROM qnm.inland_deductible WHERE effective_date = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_deductible_open: %d rows', len(frame))
    return frame


def load_inland_deductible_open_2(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland deductible rows for one inland ref and tidy the column types."""
    query = (
        "SELECT deductible_no, inland_ref, expiry_date, approved_flag, voyage_ref, gross_weight_kg "
        "FROM qnm.inland_deductible WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_deductible_open_2: %d rows', len(frame))
    return frame


def is_inland_deductible_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland deductible reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_deductible_open_3(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the inland deductible rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT deductible_no, inland_ref, expiry_date, approved_flag, voyage_ref, gross_weight_kg "
        "FROM qnm.inland_deductible WHERE gross_weight_kg = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_deductible_open_3: %d rows', len(frame))
    return frame


def load_inland_deductible_open_4(conn, status_code: str) -> pd.DataFrame:
    """Read the inland deductible rows for one status code and tidy the column types."""
    query = (
        "SELECT deductible_no, inland_ref, expiry_date, approved_flag, voyage_ref, gross_weight_kg "
        "FROM qnm.inland_deductible WHERE status_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_deductible_open_4: %d rows', len(frame))
    return frame


def load_inland_deductible_period(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the inland deductible rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT deductible_no, inland_ref, expiry_date, approved_flag, voyage_ref, gross_weight_kg "
        "FROM qnm.inland_deductible WHERE surveyor_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_deductible_period: %d rows', len(frame))
    return frame


def load_inland_deductible_delta(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the inland deductible rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT deductible_no, inland_ref, expiry_date, approved_flag, voyage_ref, gross_weight_kg "
        "FROM qnm.inland_deductible WHERE surveyor_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_deductible_delta: %d rows', len(frame))
    return frame


def load_inland_deductible_delta_2(conn, status_code: str) -> pd.DataFrame:
    """Read the inland deductible rows for one status code and tidy the column types."""
    query = (
        "SELECT deductible_no, inland_ref, expiry_date, approved_flag, voyage_ref, gross_weight_kg "
        "FROM qnm.inland_deductible WHERE status_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_inland_deductible_delta_2: %d rows', len(frame))
    return frame


