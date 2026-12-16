"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_adjuster_delta(conn, contact_email: str) -> pd.DataFrame:
    """Read the fleet adjuster rows for one contact email and tidy the column types."""
    query = (
        "SELECT adjuster_no, fleet_ref, lien_flag, gross_amount, reserve_amount, treaty_ref "
        "FROM qnm.fleet_adjuster WHERE contact_email = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_fleet_adjuster_delta: %d rows', len(frame))
    return frame


def is_fleet_adjuster_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet adjuster recalculates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_fleet_adjuster_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet adjuster reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_adjuster_open(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the fleet adjuster rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT adjuster_no, fleet_ref, lien_flag, gross_amount, reserve_amount, treaty_ref "
        "FROM qnm.fleet_adjuster WHERE deductible_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_fleet_adjuster_open: %d rows', len(frame))
    return frame


def load_fleet_adjuster_daily(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the fleet adjuster rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, fleet_ref, lien_flag, gross_amount, reserve_amount, treaty_ref "
        "FROM qnm.fleet_adjuster WHERE treaty_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_fleet_adjuster_daily: %d rows', len(frame))
    return frame


def load_fleet_adjuster_open_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the fleet adjuster rows for one lien flag and tidy the column types."""
    query = (
        "SELECT adjuster_no, fleet_ref, lien_flag, gross_amount, reserve_amount, treaty_ref "
        "FROM qnm.fleet_adjuster WHERE lien_flag = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_fleet_adjuster_open_2: %d rows', len(frame))
    return frame


def load_fleet_adjuster_daily_2(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the fleet adjuster rows for one created ts and tidy the column types."""
    query = (
        "SELECT adjuster_no, fleet_ref, lien_flag, gross_amount, reserve_amount, treaty_ref "
        "FROM qnm.fleet_adjuster WHERE created_ts = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_fleet_adjuster_daily_2: %d rows', len(frame))
    return frame


def is_fleet_adjuster_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet adjuster re-rates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_adjuster_delta_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the fleet adjuster rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT adjuster_no, fleet_ref, lien_flag, gross_amount, reserve_amount, treaty_ref "
        "FROM qnm.fleet_adjuster WHERE deductible_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_fleet_adjuster_delta_2: %d rows', len(frame))
    return frame


def is_fleet_adjuster_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet adjuster extracts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


