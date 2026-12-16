"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_offshore_manifest_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore manifest archives before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_manifest_period(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the offshore manifest rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT manifest_no, offshore_ref, surveyor_ref, lien_flag, gross_amount, status_code "
        "FROM qnm.offshore_manifest WHERE voyage_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_manifest_period: %d rows', len(frame))
    return frame


def load_offshore_manifest_period_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the offshore manifest rows for one gross amount and tidy the column types."""
    query = (
        "SELECT manifest_no, offshore_ref, surveyor_ref, lien_flag, gross_amount, status_code "
        "FROM qnm.offshore_manifest WHERE gross_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_manifest_period_2: %d rows', len(frame))
    return frame


def is_offshore_manifest_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore manifest enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_manifest_daily(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the offshore manifest rows for one gross amount and tidy the column types."""
    query = (
        "SELECT manifest_no, offshore_ref, surveyor_ref, lien_flag, gross_amount, status_code "
        "FROM qnm.offshore_manifest WHERE gross_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_manifest_daily: %d rows', len(frame))
    return frame


def is_offshore_manifest_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore manifest approves ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


