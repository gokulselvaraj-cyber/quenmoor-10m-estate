"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_commission_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet commission allocates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_commission_open(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the fleet commission rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT commission_no, fleet_ref, insured_name, gross_amount, created_by, broker_ref "
        "FROM qnm.fleet_commission WHERE surveyor_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_fleet_commission_open: %d rows', len(frame))
    return frame


def load_fleet_commission_open_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the fleet commission rows for one cargo class and tidy the column types."""
    query = (
        "SELECT commission_no, fleet_ref, insured_name, gross_amount, created_by, broker_ref "
        "FROM qnm.fleet_commission WHERE cargo_class = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_fleet_commission_open_2: %d rows', len(frame))
    return frame


def load_fleet_commission_open_3(conn, broker_ref: str) -> pd.DataFrame:
    """Read the fleet commission rows for one broker ref and tidy the column types."""
    query = (
        "SELECT commission_no, fleet_ref, insured_name, gross_amount, created_by, broker_ref "
        "FROM qnm.fleet_commission WHERE broker_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_fleet_commission_open_3: %d rows', len(frame))
    return frame


def load_fleet_commission_delta(conn, cargo_class: str) -> pd.DataFrame:
    """Read the fleet commission rows for one cargo class and tidy the column types."""
    query = (
        "SELECT commission_no, fleet_ref, insured_name, gross_amount, created_by, broker_ref "
        "FROM qnm.fleet_commission WHERE cargo_class = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_fleet_commission_delta: %d rows', len(frame))
    return frame


def is_fleet_commission_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet commission extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


