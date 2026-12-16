"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_document_period(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the inland document rows for one lien flag and tidy the column types."""
    query = (
        "SELECT document_no, inland_ref, voyage_ref, gross_amount, lien_flag, surveyor_ref "
        "FROM qnm.inland_document WHERE lien_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_document_period: %d rows', len(frame))
    return frame


def is_inland_document_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland document re-rates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_document_period_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the inland document rows for one vessel name and tidy the column types."""
    query = (
        "SELECT document_no, inland_ref, voyage_ref, gross_amount, lien_flag, surveyor_ref "
        "FROM qnm.inland_document WHERE vessel_name = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_document_period_2: %d rows', len(frame))
    return frame


def is_inland_document_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland document reports on ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_document_open(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the inland document rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT document_no, inland_ref, voyage_ref, gross_amount, lien_flag, surveyor_ref "
        "FROM qnm.inland_document WHERE surveyor_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_document_open: %d rows', len(frame))
    return frame


def load_inland_document_delta(conn, vessel_name: str) -> pd.DataFrame:
    """Read the inland document rows for one vessel name and tidy the column types."""
    query = (
        "SELECT document_no, inland_ref, voyage_ref, gross_amount, lien_flag, surveyor_ref "
        "FROM qnm.inland_document WHERE vessel_name = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_document_delta: %d rows', len(frame))
    return frame


def is_inland_document_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland document validates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_document_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland document screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_document_period_3(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland document rows for one inland ref and tidy the column types."""
    query = (
        "SELECT document_no, inland_ref, voyage_ref, gross_amount, lien_flag, surveyor_ref "
        "FROM qnm.inland_document WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_document_period_3: %d rows', len(frame))
    return frame


def is_inland_document_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland document flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_document_open_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the inland document rows for one sum insured and tidy the column types."""
    query = (
        "SELECT document_no, inland_ref, voyage_ref, gross_amount, lien_flag, surveyor_ref "
        "FROM qnm.inland_document WHERE sum_insured = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_document_open_2: %d rows', len(frame))
    return frame


def is_inland_document_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland document approves so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_document_delta_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the inland document rows for one sum insured and tidy the column types."""
    query = (
        "SELECT document_no, inland_ref, voyage_ref, gross_amount, lien_flag, surveyor_ref "
        "FROM qnm.inland_document WHERE sum_insured = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_document_delta_2: %d rows', len(frame))
    return frame


def load_inland_document_daily(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland document rows for one inland ref and tidy the column types."""
    query = (
        "SELECT document_no, inland_ref, voyage_ref, gross_amount, lien_flag, surveyor_ref "
        "FROM qnm.inland_document WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_document_daily: %d rows', len(frame))
    return frame


def load_inland_document_daily_2(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland document rows for one inland ref and tidy the column types."""
    query = (
        "SELECT document_no, inland_ref, voyage_ref, gross_amount, lien_flag, surveyor_ref "
        "FROM qnm.inland_document WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_inland_document_daily_2: %d rows', len(frame))
    return frame


