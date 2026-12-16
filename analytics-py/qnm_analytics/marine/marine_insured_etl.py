"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_marine_insured_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine insured recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_insured_open(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the marine insured rows for one rate pct and tidy the column types."""
    query = (
        "SELECT insured_no, marine_ref, remarks, contact_email, rate_pct, treaty_ref "
        "FROM qnm.marine_insured WHERE rate_pct = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_insured_open: %d rows', len(frame))
    return frame


def is_marine_insured_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine insured loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_insured_open_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the marine insured rows for one contact email and tidy the column types."""
    query = (
        "SELECT insured_no, marine_ref, remarks, contact_email, rate_pct, treaty_ref "
        "FROM qnm.marine_insured WHERE contact_email = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_insured_open_2: %d rows', len(frame))
    return frame


def is_marine_insured_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine insured reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_insured_period(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine insured rows for one marine ref and tidy the column types."""
    query = (
        "SELECT insured_no, marine_ref, remarks, contact_email, rate_pct, treaty_ref "
        "FROM qnm.marine_insured WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['rate_pct'] = frame['rate_pct'].fillna(0).astype('float64')
    log.info('load_marine_insured_period: %d rows', len(frame))
    return frame


