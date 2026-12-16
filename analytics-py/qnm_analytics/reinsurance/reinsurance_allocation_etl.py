"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_allocation_period(conn, peril_code: str) -> pd.DataFrame:
    """Read the reinsurance allocation rows for one peril code and tidy the column types."""
    query = (
        "SELECT allocation_no, reinsurance_ref, broker_ref, line_count, peril_code, expiry_date "
        "FROM qnm.reinsurance_allocation WHERE peril_code = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_allocation_period: %d rows', len(frame))
    return frame


def is_reinsurance_allocation_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance allocation validates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_allocation_daily(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the reinsurance allocation rows for one sum insured and tidy the column types."""
    query = (
        "SELECT allocation_no, reinsurance_ref, broker_ref, line_count, peril_code, expiry_date "
        "FROM qnm.reinsurance_allocation WHERE sum_insured = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_allocation_daily: %d rows', len(frame))
    return frame


def load_reinsurance_allocation_period_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance allocation rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT allocation_no, reinsurance_ref, broker_ref, line_count, peril_code, expiry_date "
        "FROM qnm.reinsurance_allocation WHERE deductible_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_allocation_period_2: %d rows', len(frame))
    return frame


def load_reinsurance_allocation_delta(conn, peril_code: str) -> pd.DataFrame:
    """Read the reinsurance allocation rows for one peril code and tidy the column types."""
    query = (
        "SELECT allocation_no, reinsurance_ref, broker_ref, line_count, peril_code, expiry_date "
        "FROM qnm.reinsurance_allocation WHERE peril_code = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_allocation_delta: %d rows', len(frame))
    return frame


def load_reinsurance_allocation_open(conn, line_count: int) -> pd.DataFrame:
    """Read the reinsurance allocation rows for one line count and tidy the column types."""
    query = (
        "SELECT allocation_no, reinsurance_ref, broker_ref, line_count, peril_code, expiry_date "
        "FROM qnm.reinsurance_allocation WHERE line_count = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_allocation_open: %d rows', len(frame))
    return frame


def is_reinsurance_allocation_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance allocation extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_allocation_delta_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance allocation rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT allocation_no, reinsurance_ref, broker_ref, line_count, peril_code, expiry_date "
        "FROM qnm.reinsurance_allocation WHERE deductible_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_allocation_delta_2: %d rows', len(frame))
    return frame


def load_reinsurance_allocation_delta_3(conn, remarks: str) -> pd.DataFrame:
    """Read the reinsurance allocation rows for one remarks and tidy the column types."""
    query = (
        "SELECT allocation_no, reinsurance_ref, broker_ref, line_count, peril_code, expiry_date "
        "FROM qnm.reinsurance_allocation WHERE remarks = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_allocation_delta_3: %d rows', len(frame))
    return frame


def load_reinsurance_allocation_open_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance allocation rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT allocation_no, reinsurance_ref, broker_ref, line_count, peril_code, expiry_date "
        "FROM qnm.reinsurance_allocation WHERE deductible_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_reinsurance_allocation_open_2: %d rows', len(frame))
    return frame


