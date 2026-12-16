"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_excess_delta(conn, excess_no: str) -> pd.DataFrame:
    """Read the offshore excess rows for one excess no and tidy the column types."""
    query = (
        "SELECT excess_no, offshore_ref, voyage_ref, currency_code, container_count, settlement_date "
        "FROM qnm.offshore_excess WHERE excess_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(excess_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_excess_delta: %d rows', len(frame))
    return frame


def load_offshore_excess_open(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the offshore excess rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT excess_no, offshore_ref, voyage_ref, currency_code, container_count, settlement_date "
        "FROM qnm.offshore_excess WHERE voyage_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_excess_open: %d rows', len(frame))
    return frame


def load_offshore_excess_open_2(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore excess rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT excess_no, offshore_ref, voyage_ref, currency_code, container_count, settlement_date "
        "FROM qnm.offshore_excess WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_excess_open_2: %d rows', len(frame))
    return frame


def load_offshore_excess_delta_2(conn, line_count: int) -> pd.DataFrame:
    """Read the offshore excess rows for one line count and tidy the column types."""
    query = (
        "SELECT excess_no, offshore_ref, voyage_ref, currency_code, container_count, settlement_date "
        "FROM qnm.offshore_excess WHERE line_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_excess_delta_2: %d rows', len(frame))
    return frame


def is_offshore_excess_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore excess reverses before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_excess_open_3(conn, vessel_name: str) -> pd.DataFrame:
    """Read the offshore excess rows for one vessel name and tidy the column types."""
    query = (
        "SELECT excess_no, offshore_ref, voyage_ref, currency_code, container_count, settlement_date "
        "FROM qnm.offshore_excess WHERE vessel_name = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_offshore_excess_open_3: %d rows', len(frame))
    return frame


