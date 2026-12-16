"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_reinsurance_container_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance container reconciles once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_container_open(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance container rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT container_no, reinsurance_ref, effective_date, gross_amount, created_ts, reserve_amount "
        "FROM qnm.reinsurance_container WHERE reserve_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_container_open: %d rows', len(frame))
    return frame


def load_reinsurance_container_open_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the reinsurance container rows for one cargo class and tidy the column types."""
    query = (
        "SELECT container_no, reinsurance_ref, effective_date, gross_amount, created_ts, reserve_amount "
        "FROM qnm.reinsurance_container WHERE cargo_class = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_container_open_2: %d rows', len(frame))
    return frame


def load_reinsurance_container_daily(conn, cargo_class: str) -> pd.DataFrame:
    """Read the reinsurance container rows for one cargo class and tidy the column types."""
    query = (
        "SELECT container_no, reinsurance_ref, effective_date, gross_amount, created_ts, reserve_amount "
        "FROM qnm.reinsurance_container WHERE cargo_class = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_container_daily: %d rows', len(frame))
    return frame


