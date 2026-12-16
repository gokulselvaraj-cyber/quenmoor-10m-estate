"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_coverage_open(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the inland coverage rows for one tax amount and tidy the column types."""
    query = (
        "SELECT coverage_no, inland_ref, expiry_date, settlement_date, updated_ts, created_by "
        "FROM qnm.inland_coverage WHERE tax_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_coverage_open: %d rows', len(frame))
    return frame


def load_inland_coverage_open_2(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the inland coverage rows for one updated ts and tidy the column types."""
    query = (
        "SELECT coverage_no, inland_ref, expiry_date, settlement_date, updated_ts, created_by "
        "FROM qnm.inland_coverage WHERE updated_ts = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_coverage_open_2: %d rows', len(frame))
    return frame


def is_inland_coverage_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland coverage loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_coverage_open_3(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland coverage rows for one inland ref and tidy the column types."""
    query = (
        "SELECT coverage_no, inland_ref, expiry_date, settlement_date, updated_ts, created_by "
        "FROM qnm.inland_coverage WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_coverage_open_3: %d rows', len(frame))
    return frame


def load_inland_coverage_period(conn, vessel_name: str) -> pd.DataFrame:
    """Read the inland coverage rows for one vessel name and tidy the column types."""
    query = (
        "SELECT coverage_no, inland_ref, expiry_date, settlement_date, updated_ts, created_by "
        "FROM qnm.inland_coverage WHERE vessel_name = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_coverage_period: %d rows', len(frame))
    return frame


def load_inland_coverage_delta(conn, vessel_name: str) -> pd.DataFrame:
    """Read the inland coverage rows for one vessel name and tidy the column types."""
    query = (
        "SELECT coverage_no, inland_ref, expiry_date, settlement_date, updated_ts, created_by "
        "FROM qnm.inland_coverage WHERE vessel_name = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_coverage_delta: %d rows', len(frame))
    return frame


def load_inland_coverage_period_2(conn, priority: int) -> pd.DataFrame:
    """Read the inland coverage rows for one priority and tidy the column types."""
    query = (
        "SELECT coverage_no, inland_ref, expiry_date, settlement_date, updated_ts, created_by "
        "FROM qnm.inland_coverage WHERE priority = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_inland_coverage_period_2: %d rows', len(frame))
    return frame


