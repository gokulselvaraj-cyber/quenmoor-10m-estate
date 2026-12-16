"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_deductible_open(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the hull deductible rows for one created ts and tidy the column types."""
    query = (
        "SELECT deductible_no, hull_ref, peril_code, insured_name, expiry_date, line_count "
        "FROM qnm.hull_deductible WHERE created_ts = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_deductible_open: %d rows', len(frame))
    return frame


def load_hull_deductible_delta(conn, remarks: str) -> pd.DataFrame:
    """Read the hull deductible rows for one remarks and tidy the column types."""
    query = (
        "SELECT deductible_no, hull_ref, peril_code, insured_name, expiry_date, line_count "
        "FROM qnm.hull_deductible WHERE remarks = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_deductible_delta: %d rows', len(frame))
    return frame


def load_hull_deductible_daily(conn, remarks: str) -> pd.DataFrame:
    """Read the hull deductible rows for one remarks and tidy the column types."""
    query = (
        "SELECT deductible_no, hull_ref, peril_code, insured_name, expiry_date, line_count "
        "FROM qnm.hull_deductible WHERE remarks = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_deductible_daily: %d rows', len(frame))
    return frame


def load_hull_deductible_delta_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the hull deductible rows for one insured name and tidy the column types."""
    query = (
        "SELECT deductible_no, hull_ref, peril_code, insured_name, expiry_date, line_count "
        "FROM qnm.hull_deductible WHERE insured_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_deductible_delta_2: %d rows', len(frame))
    return frame


def load_hull_deductible_open_2(conn, remarks: str) -> pd.DataFrame:
    """Read the hull deductible rows for one remarks and tidy the column types."""
    query = (
        "SELECT deductible_no, hull_ref, peril_code, insured_name, expiry_date, line_count "
        "FROM qnm.hull_deductible WHERE remarks = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_deductible_open_2: %d rows', len(frame))
    return frame


def is_hull_deductible_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull deductible allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_hull_deductible_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull deductible archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_hull_deductible_open_3(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the hull deductible rows for one created ts and tidy the column types."""
    query = (
        "SELECT deductible_no, hull_ref, peril_code, insured_name, expiry_date, line_count "
        "FROM qnm.hull_deductible WHERE created_ts = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_deductible_open_3: %d rows', len(frame))
    return frame


def load_hull_deductible_daily_2(conn, priority: int) -> pd.DataFrame:
    """Read the hull deductible rows for one priority and tidy the column types."""
    query = (
        "SELECT deductible_no, hull_ref, peril_code, insured_name, expiry_date, line_count "
        "FROM qnm.hull_deductible WHERE priority = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_hull_deductible_daily_2: %d rows', len(frame))
    return frame


def is_hull_deductible_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull deductible flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


