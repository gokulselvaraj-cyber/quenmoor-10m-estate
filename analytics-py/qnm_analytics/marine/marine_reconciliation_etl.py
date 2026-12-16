"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_reconciliation_delta(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine reconciliation rows for one marine ref and tidy the column types."""
    query = (
        "SELECT reconciliation_no, marine_ref, line_count, voyage_ref, effective_date, expiry_date "
        "FROM qnm.marine_reconciliation WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_reconciliation_delta: %d rows', len(frame))
    return frame


def load_marine_reconciliation_delta_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the marine reconciliation rows for one effective date and tidy the column types."""
    query = (
        "SELECT reconciliation_no, marine_ref, line_count, voyage_ref, effective_date, expiry_date "
        "FROM qnm.marine_reconciliation WHERE effective_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_reconciliation_delta_2: %d rows', len(frame))
    return frame


def load_marine_reconciliation_daily(conn, effective_date: date) -> pd.DataFrame:
    """Read the marine reconciliation rows for one effective date and tidy the column types."""
    query = (
        "SELECT reconciliation_no, marine_ref, line_count, voyage_ref, effective_date, expiry_date "
        "FROM qnm.marine_reconciliation WHERE effective_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_reconciliation_daily: %d rows', len(frame))
    return frame


def load_marine_reconciliation_period(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the marine reconciliation rows for one sum insured and tidy the column types."""
    query = (
        "SELECT reconciliation_no, marine_ref, line_count, voyage_ref, effective_date, expiry_date "
        "FROM qnm.marine_reconciliation WHERE sum_insured = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_reconciliation_period: %d rows', len(frame))
    return frame


def is_marine_reconciliation_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine reconciliation approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_reconciliation_period_2(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the marine reconciliation rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT reconciliation_no, marine_ref, line_count, voyage_ref, effective_date, expiry_date "
        "FROM qnm.marine_reconciliation WHERE voyage_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_reconciliation_period_2: %d rows', len(frame))
    return frame


def load_marine_reconciliation_delta_3(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine reconciliation rows for one marine ref and tidy the column types."""
    query = (
        "SELECT reconciliation_no, marine_ref, line_count, voyage_ref, effective_date, expiry_date "
        "FROM qnm.marine_reconciliation WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_reconciliation_delta_3: %d rows', len(frame))
    return frame


def load_marine_reconciliation_period_3(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine reconciliation rows for one marine ref and tidy the column types."""
    query = (
        "SELECT reconciliation_no, marine_ref, line_count, voyage_ref, effective_date, expiry_date "
        "FROM qnm.marine_reconciliation WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_reconciliation_period_3: %d rows', len(frame))
    return frame


def load_marine_reconciliation_period_4(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the marine reconciliation rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT reconciliation_no, marine_ref, line_count, voyage_ref, effective_date, expiry_date "
        "FROM qnm.marine_reconciliation WHERE voyage_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_reconciliation_period_4: %d rows', len(frame))
    return frame


def load_marine_reconciliation_period_5(conn, line_count: int) -> pd.DataFrame:
    """Read the marine reconciliation rows for one line count and tidy the column types."""
    query = (
        "SELECT reconciliation_no, marine_ref, line_count, voyage_ref, effective_date, expiry_date "
        "FROM qnm.marine_reconciliation WHERE line_count = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_reconciliation_period_5: %d rows', len(frame))
    return frame


def load_marine_reconciliation_period_6(conn, vessel_name: str) -> pd.DataFrame:
    """Read the marine reconciliation rows for one vessel name and tidy the column types."""
    query = (
        "SELECT reconciliation_no, marine_ref, line_count, voyage_ref, effective_date, expiry_date "
        "FROM qnm.marine_reconciliation WHERE vessel_name = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_reconciliation_period_6: %d rows', len(frame))
    return frame


def load_marine_reconciliation_delta_4(conn, expiry_date: date) -> pd.DataFrame:
    """Read the marine reconciliation rows for one expiry date and tidy the column types."""
    query = (
        "SELECT reconciliation_no, marine_ref, line_count, voyage_ref, effective_date, expiry_date "
        "FROM qnm.marine_reconciliation WHERE expiry_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_reconciliation_delta_4: %d rows', len(frame))
    return frame


def load_marine_reconciliation_period_7(conn, expiry_date: date) -> pd.DataFrame:
    """Read the marine reconciliation rows for one expiry date and tidy the column types."""
    query = (
        "SELECT reconciliation_no, marine_ref, line_count, voyage_ref, effective_date, expiry_date "
        "FROM qnm.marine_reconciliation WHERE expiry_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_marine_reconciliation_period_7: %d rows', len(frame))
    return frame


