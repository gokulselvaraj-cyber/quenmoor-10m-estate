"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_renewal_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland renewal posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_renewal_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland renewal approves before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_renewal_open(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the inland renewal rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT renewal_no, inland_ref, deductible_amount, remarks, peril_code, broker_ref "
        "FROM qnm.inland_renewal WHERE gross_weight_kg = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_inland_renewal_open: %d rows', len(frame))
    return frame


def is_inland_renewal_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland renewal re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_renewal_period(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the inland renewal rows for one tax amount and tidy the column types."""
    query = (
        "SELECT renewal_no, inland_ref, deductible_amount, remarks, peril_code, broker_ref "
        "FROM qnm.inland_renewal WHERE tax_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_inland_renewal_period: %d rows', len(frame))
    return frame


def load_inland_renewal_delta(conn, peril_code: str) -> pd.DataFrame:
    """Read the inland renewal rows for one peril code and tidy the column types."""
    query = (
        "SELECT renewal_no, inland_ref, deductible_amount, remarks, peril_code, broker_ref "
        "FROM qnm.inland_renewal WHERE peril_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_inland_renewal_delta: %d rows', len(frame))
    return frame


def load_inland_renewal_delta_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the inland renewal rows for one peril code and tidy the column types."""
    query = (
        "SELECT renewal_no, inland_ref, deductible_amount, remarks, peril_code, broker_ref "
        "FROM qnm.inland_renewal WHERE peril_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_inland_renewal_delta_2: %d rows', len(frame))
    return frame


