"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_salvage_daily(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the transit salvage rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT salvage_no, transit_ref, created_ts, rate_pct, deductible_amount, treaty_ref "
        "FROM qnm.transit_salvage WHERE deductible_amount = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_salvage_daily: %d rows', len(frame))
    return frame


def load_transit_salvage_open(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the transit salvage rows for one rate pct and tidy the column types."""
    query = (
        "SELECT salvage_no, transit_ref, created_ts, rate_pct, deductible_amount, treaty_ref "
        "FROM qnm.transit_salvage WHERE rate_pct = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_salvage_open: %d rows', len(frame))
    return frame


def load_transit_salvage_open_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the transit salvage rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT salvage_no, transit_ref, created_ts, rate_pct, deductible_amount, treaty_ref "
        "FROM qnm.transit_salvage WHERE gross_weight_kg = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_salvage_open_2: %d rows', len(frame))
    return frame


def is_transit_salvage_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit salvage archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_transit_salvage_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit salvage approves for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_salvage_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit salvage reports on for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_salvage_open_3(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the transit salvage rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT salvage_no, transit_ref, created_ts, rate_pct, deductible_amount, treaty_ref "
        "FROM qnm.transit_salvage WHERE voyage_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_transit_salvage_open_3: %d rows', len(frame))
    return frame


