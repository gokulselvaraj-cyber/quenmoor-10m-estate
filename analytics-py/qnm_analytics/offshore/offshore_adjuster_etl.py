"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_adjuster_open(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore adjuster rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, offshore_ref, approved_flag, container_count, cargo_class, created_ts "
        "FROM qnm.offshore_adjuster WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_adjuster_open: %d rows', len(frame))
    return frame


def is_offshore_adjuster_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore adjuster re-rates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_adjuster_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore adjuster re-rates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_adjuster_delta(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore adjuster rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, offshore_ref, approved_flag, container_count, cargo_class, created_ts "
        "FROM qnm.offshore_adjuster WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_adjuster_delta: %d rows', len(frame))
    return frame


def is_offshore_adjuster_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore adjuster validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_adjuster_period(conn, adjuster_no: str) -> pd.DataFrame:
    """Read the offshore adjuster rows for one adjuster no and tidy the column types."""
    query = (
        "SELECT adjuster_no, offshore_ref, approved_flag, container_count, cargo_class, created_ts "
        "FROM qnm.offshore_adjuster WHERE adjuster_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(adjuster_no,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_offshore_adjuster_period: %d rows', len(frame))
    return frame


