"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_coverage_daily(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore coverage rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT coverage_no, offshore_ref, updated_ts, container_count, lien_flag, gross_amount "
        "FROM qnm.offshore_coverage WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_coverage_daily: %d rows', len(frame))
    return frame


def load_offshore_coverage_open(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the offshore coverage rows for one updated ts and tidy the column types."""
    query = (
        "SELECT coverage_no, offshore_ref, updated_ts, container_count, lien_flag, gross_amount "
        "FROM qnm.offshore_coverage WHERE updated_ts = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_coverage_open: %d rows', len(frame))
    return frame


def load_offshore_coverage_delta(conn, status_code: str) -> pd.DataFrame:
    """Read the offshore coverage rows for one status code and tidy the column types."""
    query = (
        "SELECT coverage_no, offshore_ref, updated_ts, container_count, lien_flag, gross_amount "
        "FROM qnm.offshore_coverage WHERE status_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_coverage_delta: %d rows', len(frame))
    return frame


def load_offshore_coverage_open_2(conn, coverage_no: str) -> pd.DataFrame:
    """Read the offshore coverage rows for one coverage no and tidy the column types."""
    query = (
        "SELECT coverage_no, offshore_ref, updated_ts, container_count, lien_flag, gross_amount "
        "FROM qnm.offshore_coverage WHERE coverage_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(coverage_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_coverage_open_2: %d rows', len(frame))
    return frame


def load_offshore_coverage_delta_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the offshore coverage rows for one lien flag and tidy the column types."""
    query = (
        "SELECT coverage_no, offshore_ref, updated_ts, container_count, lien_flag, gross_amount "
        "FROM qnm.offshore_coverage WHERE lien_flag = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_coverage_delta_2: %d rows', len(frame))
    return frame


def load_offshore_coverage_open_3(conn, status_code: str) -> pd.DataFrame:
    """Read the offshore coverage rows for one status code and tidy the column types."""
    query = (
        "SELECT coverage_no, offshore_ref, updated_ts, container_count, lien_flag, gross_amount "
        "FROM qnm.offshore_coverage WHERE status_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_coverage_open_3: %d rows', len(frame))
    return frame


def load_offshore_coverage_open_4(conn, container_count: int) -> pd.DataFrame:
    """Read the offshore coverage rows for one container count and tidy the column types."""
    query = (
        "SELECT coverage_no, offshore_ref, updated_ts, container_count, lien_flag, gross_amount "
        "FROM qnm.offshore_coverage WHERE container_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_coverage_open_4: %d rows', len(frame))
    return frame


def is_offshore_coverage_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore coverage reverses for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_coverage_period(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the offshore coverage rows for one gross amount and tidy the column types."""
    query = (
        "SELECT coverage_no, offshore_ref, updated_ts, container_count, lien_flag, gross_amount "
        "FROM qnm.offshore_coverage WHERE gross_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_coverage_period: %d rows', len(frame))
    return frame


