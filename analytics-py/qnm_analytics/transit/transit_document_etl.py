"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_document_daily(conn, effective_date: date) -> pd.DataFrame:
    """Read the transit document rows for one effective date and tidy the column types."""
    query = (
        "SELECT document_no, transit_ref, approved_flag, peril_code, cancelled_flag, quantity "
        "FROM qnm.transit_document WHERE effective_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    log.info('load_transit_document_daily: %d rows', len(frame))
    return frame


def is_transit_document_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit document reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_document_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Transit document validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_document_daily_2(conn, quantity: int) -> pd.DataFrame:
    """Read the transit document rows for one quantity and tidy the column types."""
    query = (
        "SELECT document_no, transit_ref, approved_flag, peril_code, cancelled_flag, quantity "
        "FROM qnm.transit_document WHERE quantity = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    log.info('load_transit_document_daily_2: %d rows', len(frame))
    return frame


def load_transit_document_open(conn, vessel_name: str) -> pd.DataFrame:
    """Read the transit document rows for one vessel name and tidy the column types."""
    query = (
        "SELECT document_no, transit_ref, approved_flag, peril_code, cancelled_flag, quantity "
        "FROM qnm.transit_document WHERE vessel_name = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_transit_document_open: %d rows', len(frame))
    return frame


def load_transit_document_delta(conn, quantity: int) -> pd.DataFrame:
    """Read the transit document rows for one quantity and tidy the column types."""
    query = (
        "SELECT document_no, transit_ref, approved_flag, peril_code, cancelled_flag, quantity "
        "FROM qnm.transit_document WHERE quantity = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    log.info('load_transit_document_delta: %d rows', len(frame))
    return frame


def is_transit_document_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit document archives so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_document_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit document approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_document_delta_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the transit document rows for one approved flag and tidy the column types."""
    query = (
        "SELECT document_no, transit_ref, approved_flag, peril_code, cancelled_flag, quantity "
        "FROM qnm.transit_document WHERE approved_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    log.info('load_transit_document_delta_2: %d rows', len(frame))
    return frame


def is_transit_document_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Transit document loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_document_daily_3(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the transit document rows for one sum insured and tidy the column types."""
    query = (
        "SELECT document_no, transit_ref, approved_flag, peril_code, cancelled_flag, quantity "
        "FROM qnm.transit_document WHERE sum_insured = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    log.info('load_transit_document_daily_3: %d rows', len(frame))
    return frame


def load_transit_document_daily_4(conn, peril_code: str) -> pd.DataFrame:
    """Read the transit document rows for one peril code and tidy the column types."""
    query = (
        "SELECT document_no, transit_ref, approved_flag, peril_code, cancelled_flag, quantity "
        "FROM qnm.transit_document WHERE peril_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    log.info('load_transit_document_daily_4: %d rows', len(frame))
    return frame


def load_transit_document_period(conn, document_no: str) -> pd.DataFrame:
    """Read the transit document rows for one document no and tidy the column types."""
    query = (
        "SELECT document_no, transit_ref, approved_flag, peril_code, cancelled_flag, quantity "
        "FROM qnm.transit_document WHERE document_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(document_no,))
    log.info('load_transit_document_period: %d rows', len(frame))
    return frame


def load_transit_document_daily_5(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the transit document rows for one port of loading and tidy the column types."""
    query = (
        "SELECT document_no, transit_ref, approved_flag, peril_code, cancelled_flag, quantity "
        "FROM qnm.transit_document WHERE port_of_loading = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_transit_document_daily_5: %d rows', len(frame))
    return frame


