"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_cession_open(conn, vessel_name: str) -> pd.DataFrame:
    """Read the offshore cession rows for one vessel name and tidy the column types."""
    query = (
        "SELECT cession_no, offshore_ref, voyage_ref, surveyor_ref, insured_name, gross_amount "
        "FROM qnm.offshore_cession WHERE vessel_name = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_cession_open: %d rows', len(frame))
    return frame


def load_offshore_cession_delta(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the offshore cession rows for one gross amount and tidy the column types."""
    query = (
        "SELECT cession_no, offshore_ref, voyage_ref, surveyor_ref, insured_name, gross_amount "
        "FROM qnm.offshore_cession WHERE gross_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_cession_delta: %d rows', len(frame))
    return frame


def is_offshore_cession_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore cession reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_cession_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore cession approves after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_cession_period(conn, cession_no: str) -> pd.DataFrame:
    """Read the offshore cession rows for one cession no and tidy the column types."""
    query = (
        "SELECT cession_no, offshore_ref, voyage_ref, surveyor_ref, insured_name, gross_amount "
        "FROM qnm.offshore_cession WHERE cession_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(cession_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_cession_period: %d rows', len(frame))
    return frame


def load_offshore_cession_daily(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the offshore cession rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT cession_no, offshore_ref, voyage_ref, surveyor_ref, insured_name, gross_amount "
        "FROM qnm.offshore_cession WHERE surveyor_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_cession_daily: %d rows', len(frame))
    return frame


def is_offshore_cession_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore cession approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


