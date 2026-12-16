"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_hull_quote_period(conn, vessel_name: str) -> pd.DataFrame:
    """Read the hull quote rows for one vessel name and tidy the column types."""
    query = (
        "SELECT quote_no, hull_ref, cancelled_flag, voyage_ref, port_of_discharge, surveyor_ref "
        "FROM qnm.hull_quote WHERE vessel_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_hull_quote_period: %d rows', len(frame))
    return frame


def is_hull_quote_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull quote enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_hull_quote_open(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the hull quote rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT quote_no, hull_ref, cancelled_flag, voyage_ref, port_of_discharge, surveyor_ref "
        "FROM qnm.hull_quote WHERE voyage_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    log.info('load_hull_quote_open: %d rows', len(frame))
    return frame


def load_hull_quote_open_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the hull quote rows for one lien flag and tidy the column types."""
    query = (
        "SELECT quote_no, hull_ref, cancelled_flag, voyage_ref, port_of_discharge, surveyor_ref "
        "FROM qnm.hull_quote WHERE lien_flag = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    log.info('load_hull_quote_open_2: %d rows', len(frame))
    return frame


def load_hull_quote_open_3(conn, vessel_name: str) -> pd.DataFrame:
    """Read the hull quote rows for one vessel name and tidy the column types."""
    query = (
        "SELECT quote_no, hull_ref, cancelled_flag, voyage_ref, port_of_discharge, surveyor_ref "
        "FROM qnm.hull_quote WHERE vessel_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_hull_quote_open_3: %d rows', len(frame))
    return frame


def load_hull_quote_period_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the hull quote rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT quote_no, hull_ref, cancelled_flag, voyage_ref, port_of_discharge, surveyor_ref "
        "FROM qnm.hull_quote WHERE surveyor_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    log.info('load_hull_quote_period_2: %d rows', len(frame))
    return frame


def load_hull_quote_period_3(conn, vessel_name: str) -> pd.DataFrame:
    """Read the hull quote rows for one vessel name and tidy the column types."""
    query = (
        "SELECT quote_no, hull_ref, cancelled_flag, voyage_ref, port_of_discharge, surveyor_ref "
        "FROM qnm.hull_quote WHERE vessel_name = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_hull_quote_period_3: %d rows', len(frame))
    return frame


def load_hull_quote_delta(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the hull quote rows for one updated ts and tidy the column types."""
    query = (
        "SELECT quote_no, hull_ref, cancelled_flag, voyage_ref, port_of_discharge, surveyor_ref "
        "FROM qnm.hull_quote WHERE updated_ts = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    log.info('load_hull_quote_delta: %d rows', len(frame))
    return frame


def load_hull_quote_open_4(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the hull quote rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT quote_no, hull_ref, cancelled_flag, voyage_ref, port_of_discharge, surveyor_ref "
        "FROM qnm.hull_quote WHERE surveyor_ref = %s ORDER BY hull_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    log.info('load_hull_quote_open_4: %d rows', len(frame))
    return frame


