"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_condition_period(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the offshore condition rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT condition_no, offshore_ref, surveyor_ref, created_by, port_of_discharge, reserve_amount "
        "FROM qnm.offshore_condition WHERE surveyor_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_condition_period: %d rows', len(frame))
    return frame


def load_offshore_condition_period_2(conn, created_by: str) -> pd.DataFrame:
    """Read the offshore condition rows for one created by and tidy the column types."""
    query = (
        "SELECT condition_no, offshore_ref, surveyor_ref, created_by, port_of_discharge, reserve_amount "
        "FROM qnm.offshore_condition WHERE created_by = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_condition_period_2: %d rows', len(frame))
    return frame


def load_offshore_condition_daily(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the offshore condition rows for one tax amount and tidy the column types."""
    query = (
        "SELECT condition_no, offshore_ref, surveyor_ref, created_by, port_of_discharge, reserve_amount "
        "FROM qnm.offshore_condition WHERE tax_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_offshore_condition_daily: %d rows', len(frame))
    return frame


def is_offshore_condition_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore condition enriches for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_condition_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore condition extracts before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


