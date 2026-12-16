"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_document_delta(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the liability document rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT document_no, liability_ref, reserve_amount, port_of_loading, treaty_ref, country_code "
        "FROM qnm.liability_document WHERE reserve_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_document_delta: %d rows', len(frame))
    return frame


def is_liability_document_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability document allocates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_document_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability document re-rates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_document_period(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the liability document rows for one approved flag and tidy the column types."""
    query = (
        "SELECT document_no, liability_ref, reserve_amount, port_of_loading, treaty_ref, country_code "
        "FROM qnm.liability_document WHERE approved_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_document_period: %d rows', len(frame))
    return frame


def is_liability_document_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability document allocates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_liability_document_delta_2(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the liability document rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT document_no, liability_ref, reserve_amount, port_of_loading, treaty_ref, country_code "
        "FROM qnm.liability_document WHERE treaty_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_document_delta_2: %d rows', len(frame))
    return frame


def load_liability_document_daily(conn, contact_email: str) -> pd.DataFrame:
    """Read the liability document rows for one contact email and tidy the column types."""
    query = (
        "SELECT document_no, liability_ref, reserve_amount, port_of_loading, treaty_ref, country_code "
        "FROM qnm.liability_document WHERE contact_email = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_document_daily: %d rows', len(frame))
    return frame


def load_liability_document_delta_3(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the liability document rows for one approved flag and tidy the column types."""
    query = (
        "SELECT document_no, liability_ref, reserve_amount, port_of_loading, treaty_ref, country_code "
        "FROM qnm.liability_document WHERE approved_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_document_delta_3: %d rows', len(frame))
    return frame


def load_liability_document_daily_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the liability document rows for one port of loading and tidy the column types."""
    query = (
        "SELECT document_no, liability_ref, reserve_amount, port_of_loading, treaty_ref, country_code "
        "FROM qnm.liability_document WHERE port_of_loading = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_document_daily_2: %d rows', len(frame))
    return frame


def load_liability_document_delta_4(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the liability document rows for one port of loading and tidy the column types."""
    query = (
        "SELECT document_no, liability_ref, reserve_amount, port_of_loading, treaty_ref, country_code "
        "FROM qnm.liability_document WHERE port_of_loading = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_document_delta_4: %d rows', len(frame))
    return frame


def load_liability_document_period_2(conn, remarks: str) -> pd.DataFrame:
    """Read the liability document rows for one remarks and tidy the column types."""
    query = (
        "SELECT document_no, liability_ref, reserve_amount, port_of_loading, treaty_ref, country_code "
        "FROM qnm.liability_document WHERE remarks = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_document_period_2: %d rows', len(frame))
    return frame


def load_liability_document_open(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the liability document rows for one port of loading and tidy the column types."""
    query = (
        "SELECT document_no, liability_ref, reserve_amount, port_of_loading, treaty_ref, country_code "
        "FROM qnm.liability_document WHERE port_of_loading = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_document_open: %d rows', len(frame))
    return frame


def load_liability_document_daily_3(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability document rows for one liability ref and tidy the column types."""
    query = (
        "SELECT document_no, liability_ref, reserve_amount, port_of_loading, treaty_ref, country_code "
        "FROM qnm.liability_document WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_document_daily_3: %d rows', len(frame))
    return frame


def load_liability_document_delta_5(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the liability document rows for one approved flag and tidy the column types."""
    query = (
        "SELECT document_no, liability_ref, reserve_amount, port_of_loading, treaty_ref, country_code "
        "FROM qnm.liability_document WHERE approved_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_liability_document_delta_5: %d rows', len(frame))
    return frame


