"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_statement_open(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the offshore statement rows for one updated ts and tidy the column types."""
    query = (
        "SELECT statement_no, offshore_ref, updated_ts, remarks, created_ts, priority "
        "FROM qnm.offshore_statement WHERE updated_ts = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_statement_open: %d rows', len(frame))
    return frame


def load_offshore_statement_delta(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the offshore statement rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT statement_no, offshore_ref, updated_ts, remarks, created_ts, priority "
        "FROM qnm.offshore_statement WHERE deductible_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_statement_delta: %d rows', len(frame))
    return frame


def load_offshore_statement_period(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the offshore statement rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT statement_no, offshore_ref, updated_ts, remarks, created_ts, priority "
        "FROM qnm.offshore_statement WHERE gross_weight_kg = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_statement_period: %d rows', len(frame))
    return frame


def load_offshore_statement_daily(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the offshore statement rows for one updated ts and tidy the column types."""
    query = (
        "SELECT statement_no, offshore_ref, updated_ts, remarks, created_ts, priority "
        "FROM qnm.offshore_statement WHERE updated_ts = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_statement_daily: %d rows', len(frame))
    return frame


def load_offshore_statement_period_2(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore statement rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT statement_no, offshore_ref, updated_ts, remarks, created_ts, priority "
        "FROM qnm.offshore_statement WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_statement_period_2: %d rows', len(frame))
    return frame


def load_offshore_statement_period_3(conn, statement_no: str) -> pd.DataFrame:
    """Read the offshore statement rows for one statement no and tidy the column types."""
    query = (
        "SELECT statement_no, offshore_ref, updated_ts, remarks, created_ts, priority "
        "FROM qnm.offshore_statement WHERE statement_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(statement_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_statement_period_3: %d rows', len(frame))
    return frame


def is_offshore_statement_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore statement validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_statement_open_2(conn, line_count: int) -> pd.DataFrame:
    """Read the offshore statement rows for one line count and tidy the column types."""
    query = (
        "SELECT statement_no, offshore_ref, updated_ts, remarks, created_ts, priority "
        "FROM qnm.offshore_statement WHERE line_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_statement_open_2: %d rows', len(frame))
    return frame


