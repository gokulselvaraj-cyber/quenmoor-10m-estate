"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_peril_period(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the reinsurance peril rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT peril_no, reinsurance_ref, voyage_ref, expiry_date, vessel_name, approved_flag "
        "FROM qnm.reinsurance_peril WHERE voyage_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_peril_period: %d rows', len(frame))
    return frame


def load_reinsurance_peril_daily(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the reinsurance peril rows for one updated ts and tidy the column types."""
    query = (
        "SELECT peril_no, reinsurance_ref, voyage_ref, expiry_date, vessel_name, approved_flag "
        "FROM qnm.reinsurance_peril WHERE updated_ts = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_peril_daily: %d rows', len(frame))
    return frame


def is_reinsurance_peril_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance peril loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_peril_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance peril flags for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_peril_period_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the reinsurance peril rows for one effective date and tidy the column types."""
    query = (
        "SELECT peril_no, reinsurance_ref, voyage_ref, expiry_date, vessel_name, approved_flag "
        "FROM qnm.reinsurance_peril WHERE effective_date = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_peril_period_2: %d rows', len(frame))
    return frame


def load_reinsurance_peril_daily_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the reinsurance peril rows for one effective date and tidy the column types."""
    query = (
        "SELECT peril_no, reinsurance_ref, voyage_ref, expiry_date, vessel_name, approved_flag "
        "FROM qnm.reinsurance_peril WHERE effective_date = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_peril_daily_2: %d rows', len(frame))
    return frame


def load_reinsurance_peril_open(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance peril rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT peril_no, reinsurance_ref, voyage_ref, expiry_date, vessel_name, approved_flag "
        "FROM qnm.reinsurance_peril WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_peril_open: %d rows', len(frame))
    return frame


def load_reinsurance_peril_daily_3(conn, expiry_date: date) -> pd.DataFrame:
    """Read the reinsurance peril rows for one expiry date and tidy the column types."""
    query = (
        "SELECT peril_no, reinsurance_ref, voyage_ref, expiry_date, vessel_name, approved_flag "
        "FROM qnm.reinsurance_peril WHERE expiry_date = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_peril_daily_3: %d rows', len(frame))
    return frame


