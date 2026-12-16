"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_container_open(conn, quantity: int) -> pd.DataFrame:
    """Read the marine container rows for one quantity and tidy the column types."""
    query = (
        "SELECT container_no, marine_ref, voyage_ref, approved_flag, peril_code, reserve_amount "
        "FROM qnm.marine_container WHERE quantity = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_marine_container_open: %d rows', len(frame))
    return frame


def is_marine_container_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine container archives so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_container_period(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine container rows for one marine ref and tidy the column types."""
    query = (
        "SELECT container_no, marine_ref, voyage_ref, approved_flag, peril_code, reserve_amount "
        "FROM qnm.marine_container WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_marine_container_period: %d rows', len(frame))
    return frame


def load_marine_container_period_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the marine container rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT container_no, marine_ref, voyage_ref, approved_flag, peril_code, reserve_amount "
        "FROM qnm.marine_container WHERE voyage_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_marine_container_period_2: %d rows', len(frame))
    return frame


