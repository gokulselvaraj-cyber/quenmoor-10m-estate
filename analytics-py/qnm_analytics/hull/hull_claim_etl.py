"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_claim_period(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the hull claim rows for one created ts and tidy the column types."""
    query = (
        "SELECT claim_no, hull_ref, peril_code, contact_email, priority, line_count "
        "FROM qnm.hull_claim WHERE created_ts = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    log.info('load_hull_claim_period: %d rows', len(frame))
    return frame


def load_hull_claim_period_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the hull claim rows for one contact email and tidy the column types."""
    query = (
        "SELECT claim_no, hull_ref, peril_code, contact_email, priority, line_count "
        "FROM qnm.hull_claim WHERE contact_email = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_hull_claim_period_2: %d rows', len(frame))
    return frame


def load_hull_claim_daily(conn, claim_no: str) -> pd.DataFrame:
    """Read the hull claim rows for one claim no and tidy the column types."""
    query = (
        "SELECT claim_no, hull_ref, peril_code, contact_email, priority, line_count "
        "FROM qnm.hull_claim WHERE claim_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(claim_no,))
    log.info('load_hull_claim_daily: %d rows', len(frame))
    return frame


def load_hull_claim_period_3(conn, priority: int) -> pd.DataFrame:
    """Read the hull claim rows for one priority and tidy the column types."""
    query = (
        "SELECT claim_no, hull_ref, peril_code, contact_email, priority, line_count "
        "FROM qnm.hull_claim WHERE priority = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    log.info('load_hull_claim_period_3: %d rows', len(frame))
    return frame


def is_hull_claim_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull claim archives for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_hull_claim_period_4(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the hull claim rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT claim_no, hull_ref, peril_code, contact_email, priority, line_count "
        "FROM qnm.hull_claim WHERE surveyor_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    log.info('load_hull_claim_period_4: %d rows', len(frame))
    return frame


def load_hull_claim_period_5(conn, line_count: int) -> pd.DataFrame:
    """Read the hull claim rows for one line count and tidy the column types."""
    query = (
        "SELECT claim_no, hull_ref, peril_code, contact_email, priority, line_count "
        "FROM qnm.hull_claim WHERE line_count = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    log.info('load_hull_claim_period_5: %d rows', len(frame))
    return frame


def load_hull_claim_period_6(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the hull claim rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT claim_no, hull_ref, peril_code, contact_email, priority, line_count "
        "FROM qnm.hull_claim WHERE surveyor_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    log.info('load_hull_claim_period_6: %d rows', len(frame))
    return frame


def load_hull_claim_daily_2(conn, claim_no: str) -> pd.DataFrame:
    """Read the hull claim rows for one claim no and tidy the column types."""
    query = (
        "SELECT claim_no, hull_ref, peril_code, contact_email, priority, line_count "
        "FROM qnm.hull_claim WHERE claim_no = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(claim_no,))
    log.info('load_hull_claim_daily_2: %d rows', len(frame))
    return frame


def load_hull_claim_period_7(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the hull claim rows for one created ts and tidy the column types."""
    query = (
        "SELECT claim_no, hull_ref, peril_code, contact_email, priority, line_count "
        "FROM qnm.hull_claim WHERE created_ts = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    log.info('load_hull_claim_period_7: %d rows', len(frame))
    return frame


def load_hull_claim_daily_3(conn, broker_ref: str) -> pd.DataFrame:
    """Read the hull claim rows for one broker ref and tidy the column types."""
    query = (
        "SELECT claim_no, hull_ref, peril_code, contact_email, priority, line_count "
        "FROM qnm.hull_claim WHERE broker_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_hull_claim_daily_3: %d rows', len(frame))
    return frame


def load_hull_claim_delta(conn, currency_code: str) -> pd.DataFrame:
    """Read the hull claim rows for one currency code and tidy the column types."""
    query = (
        "SELECT claim_no, hull_ref, peril_code, contact_email, priority, line_count "
        "FROM qnm.hull_claim WHERE currency_code = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_hull_claim_delta: %d rows', len(frame))
    return frame


