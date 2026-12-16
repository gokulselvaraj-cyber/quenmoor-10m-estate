"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_offshore_hold_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore hold recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_hold_open(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the offshore hold rows for one tax amount and tidy the column types."""
    query = (
        "SELECT hold_no, offshore_ref, gross_amount, country_code, line_count, vessel_name "
        "FROM qnm.offshore_hold WHERE tax_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_hold_open: %d rows', len(frame))
    return frame


def load_offshore_hold_period(conn, settlement_date: date) -> pd.DataFrame:
    """Read the offshore hold rows for one settlement date and tidy the column types."""
    query = (
        "SELECT hold_no, offshore_ref, gross_amount, country_code, line_count, vessel_name "
        "FROM qnm.offshore_hold WHERE settlement_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_hold_period: %d rows', len(frame))
    return frame


def load_offshore_hold_open_2(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore hold rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT hold_no, offshore_ref, gross_amount, country_code, line_count, vessel_name "
        "FROM qnm.offshore_hold WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_offshore_hold_open_2: %d rows', len(frame))
    return frame


