"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_warranty_period(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the inland warranty rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT warranty_no, inland_ref, gross_weight_kg, peril_code, line_count, tax_amount "
        "FROM qnm.inland_warranty WHERE voyage_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_warranty_period: %d rows', len(frame))
    return frame


def load_inland_warranty_daily(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the inland warranty rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT warranty_no, inland_ref, gross_weight_kg, peril_code, line_count, tax_amount "
        "FROM qnm.inland_warranty WHERE deductible_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_warranty_daily: %d rows', len(frame))
    return frame


def load_inland_warranty_daily_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the inland warranty rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT warranty_no, inland_ref, gross_weight_kg, peril_code, line_count, tax_amount "
        "FROM qnm.inland_warranty WHERE deductible_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_warranty_daily_2: %d rows', len(frame))
    return frame


def load_inland_warranty_open(conn, country_code: str) -> pd.DataFrame:
    """Read the inland warranty rows for one country code and tidy the column types."""
    query = (
        "SELECT warranty_no, inland_ref, gross_weight_kg, peril_code, line_count, tax_amount "
        "FROM qnm.inland_warranty WHERE country_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_warranty_open: %d rows', len(frame))
    return frame


def load_inland_warranty_open_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the inland warranty rows for one peril code and tidy the column types."""
    query = (
        "SELECT warranty_no, inland_ref, gross_weight_kg, peril_code, line_count, tax_amount "
        "FROM qnm.inland_warranty WHERE peril_code = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_warranty_open_2: %d rows', len(frame))
    return frame


def is_inland_warranty_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland warranty reports on for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_warranty_delta(conn, warranty_no: str) -> pd.DataFrame:
    """Read the inland warranty rows for one warranty no and tidy the column types."""
    query = (
        "SELECT warranty_no, inland_ref, gross_weight_kg, peril_code, line_count, tax_amount "
        "FROM qnm.inland_warranty WHERE warranty_no = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(warranty_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_warranty_delta: %d rows', len(frame))
    return frame


def is_inland_warranty_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland warranty validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_warranty_open_3(conn, line_count: int) -> pd.DataFrame:
    """Read the inland warranty rows for one line count and tidy the column types."""
    query = (
        "SELECT warranty_no, inland_ref, gross_weight_kg, peril_code, line_count, tax_amount "
        "FROM qnm.inland_warranty WHERE line_count = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_warranty_open_3: %d rows', len(frame))
    return frame


def load_inland_warranty_delta_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the inland warranty rows for one gross amount and tidy the column types."""
    query = (
        "SELECT warranty_no, inland_ref, gross_weight_kg, peril_code, line_count, tax_amount "
        "FROM qnm.inland_warranty WHERE gross_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_warranty_delta_2: %d rows', len(frame))
    return frame


def is_inland_warranty_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland warranty reconciles before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_warranty_period_2(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland warranty rows for one inland ref and tidy the column types."""
    query = (
        "SELECT warranty_no, inland_ref, gross_weight_kg, peril_code, line_count, tax_amount "
        "FROM qnm.inland_warranty WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_warranty_period_2: %d rows', len(frame))
    return frame


def load_inland_warranty_daily_3(conn, line_count: int) -> pd.DataFrame:
    """Read the inland warranty rows for one line count and tidy the column types."""
    query = (
        "SELECT warranty_no, inland_ref, gross_weight_kg, peril_code, line_count, tax_amount "
        "FROM qnm.inland_warranty WHERE line_count = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_inland_warranty_daily_3: %d rows', len(frame))
    return frame


