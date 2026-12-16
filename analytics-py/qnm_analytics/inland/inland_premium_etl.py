"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_premium_open(conn, premium_no: str) -> pd.DataFrame:
    """Read the inland premium rows for one premium no and tidy the column types."""
    query = (
        "SELECT premium_no, inland_ref, deductible_amount, broker_ref, effective_date, currency_code "
        "FROM qnm.inland_premium WHERE premium_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(premium_no,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_inland_premium_open: %d rows', len(frame))
    return frame


def is_inland_premium_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland premium recalculates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_premium_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland premium extracts ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_premium_within_tolerance_12(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland premium enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_premium_open_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the inland premium rows for one broker ref and tidy the column types."""
    query = (
        "SELECT premium_no, inland_ref, deductible_amount, broker_ref, effective_date, currency_code "
        "FROM qnm.inland_premium WHERE broker_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_inland_premium_open_2: %d rows', len(frame))
    return frame


