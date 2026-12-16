"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_endorsement_open(conn, status_code: str) -> pd.DataFrame:
    """Read the fleet endorsement rows for one status code and tidy the column types."""
    query = (
        "SELECT endorsement_no, fleet_ref, surveyor_ref, cargo_class, priority, tax_amount "
        "FROM qnm.fleet_endorsement WHERE status_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_endorsement_open: %d rows', len(frame))
    return frame


def load_fleet_endorsement_daily(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the fleet endorsement rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT endorsement_no, fleet_ref, surveyor_ref, cargo_class, priority, tax_amount "
        "FROM qnm.fleet_endorsement WHERE surveyor_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_endorsement_daily: %d rows', len(frame))
    return frame


def load_fleet_endorsement_daily_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the fleet endorsement rows for one rate pct and tidy the column types."""
    query = (
        "SELECT endorsement_no, fleet_ref, surveyor_ref, cargo_class, priority, tax_amount "
        "FROM qnm.fleet_endorsement WHERE rate_pct = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_endorsement_daily_2: %d rows', len(frame))
    return frame


def is_fleet_endorsement_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet endorsement posts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_fleet_endorsement_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet endorsement recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_endorsement_daily_3(conn, status_code: str) -> pd.DataFrame:
    """Read the fleet endorsement rows for one status code and tidy the column types."""
    query = (
        "SELECT endorsement_no, fleet_ref, surveyor_ref, cargo_class, priority, tax_amount "
        "FROM qnm.fleet_endorsement WHERE status_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_endorsement_daily_3: %d rows', len(frame))
    return frame


def load_fleet_endorsement_delta(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the fleet endorsement rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT endorsement_no, fleet_ref, surveyor_ref, cargo_class, priority, tax_amount "
        "FROM qnm.fleet_endorsement WHERE voyage_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_endorsement_delta: %d rows', len(frame))
    return frame


def is_fleet_endorsement_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet endorsement posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_endorsement_period(conn, endorsement_no: str) -> pd.DataFrame:
    """Read the fleet endorsement rows for one endorsement no and tidy the column types."""
    query = (
        "SELECT endorsement_no, fleet_ref, surveyor_ref, cargo_class, priority, tax_amount "
        "FROM qnm.fleet_endorsement WHERE endorsement_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(endorsement_no,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_endorsement_period: %d rows', len(frame))
    return frame


def load_fleet_endorsement_period_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the fleet endorsement rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT endorsement_no, fleet_ref, surveyor_ref, cargo_class, priority, tax_amount "
        "FROM qnm.fleet_endorsement WHERE surveyor_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_endorsement_period_2: %d rows', len(frame))
    return frame


def load_fleet_endorsement_period_3(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the fleet endorsement rows for one rate pct and tidy the column types."""
    query = (
        "SELECT endorsement_no, fleet_ref, surveyor_ref, cargo_class, priority, tax_amount "
        "FROM qnm.fleet_endorsement WHERE rate_pct = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_endorsement_period_3: %d rows', len(frame))
    return frame


def load_fleet_endorsement_daily_4(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the fleet endorsement rows for one tax amount and tidy the column types."""
    query = (
        "SELECT endorsement_no, fleet_ref, surveyor_ref, cargo_class, priority, tax_amount "
        "FROM qnm.fleet_endorsement WHERE tax_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_fleet_endorsement_daily_4: %d rows', len(frame))
    return frame


def is_fleet_endorsement_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet endorsement reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


