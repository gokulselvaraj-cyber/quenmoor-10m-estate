"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_accumulation_daily(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the inland accumulation rows for one approved flag and tidy the column types."""
    query = (
        "SELECT accumulation_no, inland_ref, voyage_ref, gross_amount, expiry_date, line_count "
        "FROM qnm.inland_accumulation WHERE approved_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_accumulation_daily: %d rows', len(frame))
    return frame


def is_inland_accumulation_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland accumulation screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_accumulation_open(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the inland accumulation rows for one lien flag and tidy the column types."""
    query = (
        "SELECT accumulation_no, inland_ref, voyage_ref, gross_amount, expiry_date, line_count "
        "FROM qnm.inland_accumulation WHERE lien_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_accumulation_open: %d rows', len(frame))
    return frame


def is_inland_accumulation_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland accumulation archives when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_accumulation_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland accumulation allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_accumulation_daily_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the inland accumulation rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT accumulation_no, inland_ref, voyage_ref, gross_amount, expiry_date, line_count "
        "FROM qnm.inland_accumulation WHERE gross_weight_kg = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_inland_accumulation_daily_2: %d rows', len(frame))
    return frame


