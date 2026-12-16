"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_coverage_daily(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the marine coverage rows for one net amount and tidy the column types."""
    query = (
        "SELECT coverage_no, marine_ref, updated_ts, effective_date, settlement_date, treaty_ref "
        "FROM qnm.marine_coverage WHERE net_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_coverage_daily: %d rows', len(frame))
    return frame


def load_marine_coverage_period(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the marine coverage rows for one updated ts and tidy the column types."""
    query = (
        "SELECT coverage_no, marine_ref, updated_ts, effective_date, settlement_date, treaty_ref "
        "FROM qnm.marine_coverage WHERE updated_ts = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_coverage_period: %d rows', len(frame))
    return frame


def load_marine_coverage_period_2(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the marine coverage rows for one updated ts and tidy the column types."""
    query = (
        "SELECT coverage_no, marine_ref, updated_ts, effective_date, settlement_date, treaty_ref "
        "FROM qnm.marine_coverage WHERE updated_ts = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_coverage_period_2: %d rows', len(frame))
    return frame


def load_marine_coverage_daily_2(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine coverage rows for one marine ref and tidy the column types."""
    query = (
        "SELECT coverage_no, marine_ref, updated_ts, effective_date, settlement_date, treaty_ref "
        "FROM qnm.marine_coverage WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_coverage_daily_2: %d rows', len(frame))
    return frame


def is_marine_coverage_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Marine coverage validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_coverage_daily_3(conn, coverage_no: str) -> pd.DataFrame:
    """Read the marine coverage rows for one coverage no and tidy the column types."""
    query = (
        "SELECT coverage_no, marine_ref, updated_ts, effective_date, settlement_date, treaty_ref "
        "FROM qnm.marine_coverage WHERE coverage_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(coverage_no,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_coverage_daily_3: %d rows', len(frame))
    return frame


def load_marine_coverage_daily_4(conn, cargo_class: str) -> pd.DataFrame:
    """Read the marine coverage rows for one cargo class and tidy the column types."""
    query = (
        "SELECT coverage_no, marine_ref, updated_ts, effective_date, settlement_date, treaty_ref "
        "FROM qnm.marine_coverage WHERE cargo_class = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_coverage_daily_4: %d rows', len(frame))
    return frame


def is_marine_coverage_within_tolerance_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine coverage reverses ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_coverage_delta(conn, effective_date: date) -> pd.DataFrame:
    """Read the marine coverage rows for one effective date and tidy the column types."""
    query = (
        "SELECT coverage_no, marine_ref, updated_ts, effective_date, settlement_date, treaty_ref "
        "FROM qnm.marine_coverage WHERE effective_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_coverage_delta: %d rows', len(frame))
    return frame


def load_marine_coverage_delta_2(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the marine coverage rows for one updated ts and tidy the column types."""
    query = (
        "SELECT coverage_no, marine_ref, updated_ts, effective_date, settlement_date, treaty_ref "
        "FROM qnm.marine_coverage WHERE updated_ts = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_coverage_delta_2: %d rows', len(frame))
    return frame


def load_marine_coverage_open(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the marine coverage rows for one rate pct and tidy the column types."""
    query = (
        "SELECT coverage_no, marine_ref, updated_ts, effective_date, settlement_date, treaty_ref "
        "FROM qnm.marine_coverage WHERE rate_pct = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_coverage_open: %d rows', len(frame))
    return frame


