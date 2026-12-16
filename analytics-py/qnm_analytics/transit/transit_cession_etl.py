"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_cession_daily(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the transit cession rows for one lien flag and tidy the column types."""
    query = (
        "SELECT cession_no, transit_ref, cargo_class, lien_flag, created_ts, deductible_amount "
        "FROM qnm.transit_cession WHERE lien_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_cession_daily: %d rows', len(frame))
    return frame


def load_transit_cession_open(conn, cargo_class: str) -> pd.DataFrame:
    """Read the transit cession rows for one cargo class and tidy the column types."""
    query = (
        "SELECT cession_no, transit_ref, cargo_class, lien_flag, created_ts, deductible_amount "
        "FROM qnm.transit_cession WHERE cargo_class = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_cession_open: %d rows', len(frame))
    return frame


def load_transit_cession_delta(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit cession rows for one transit ref and tidy the column types."""
    query = (
        "SELECT cession_no, transit_ref, cargo_class, lien_flag, created_ts, deductible_amount "
        "FROM qnm.transit_cession WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_cession_delta: %d rows', len(frame))
    return frame


def is_transit_cession_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit cession reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


