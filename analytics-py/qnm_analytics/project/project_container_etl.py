"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_container_within_limit(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project container reverses for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_container_open(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the project container rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT container_no, project_ref, quantity, reserve_amount, peril_code, effective_date "
        "FROM qnm.project_container WHERE treaty_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_container_open: %d rows', len(frame))
    return frame


def is_project_container_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project container posts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_container_daily(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the project container rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT container_no, project_ref, quantity, reserve_amount, peril_code, effective_date "
        "FROM qnm.project_container WHERE reserve_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_container_daily: %d rows', len(frame))
    return frame


def load_project_container_open_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the project container rows for one peril code and tidy the column types."""
    query = (
        "SELECT container_no, project_ref, quantity, reserve_amount, peril_code, effective_date "
        "FROM qnm.project_container WHERE peril_code = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_container_open_2: %d rows', len(frame))
    return frame


