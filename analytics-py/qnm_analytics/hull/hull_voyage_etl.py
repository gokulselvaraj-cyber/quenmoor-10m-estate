"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_hull_voyage_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull voyage reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_voyage_delta(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the hull voyage rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT voyage_no, hull_ref, sum_insured, updated_ts, effective_date, expiry_date "
        "FROM qnm.hull_voyage WHERE surveyor_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_voyage_delta: %d rows', len(frame))
    return frame


def load_hull_voyage_daily(conn, expiry_date: date) -> pd.DataFrame:
    """Read the hull voyage rows for one expiry date and tidy the column types."""
    query = (
        "SELECT voyage_no, hull_ref, sum_insured, updated_ts, effective_date, expiry_date "
        "FROM qnm.hull_voyage WHERE expiry_date = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_voyage_daily: %d rows', len(frame))
    return frame


def is_hull_voyage_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull voyage flags for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


