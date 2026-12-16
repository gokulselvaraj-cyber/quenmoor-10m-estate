"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_reinsurance_coverage_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance coverage screens for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_coverage_delta(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance coverage rows for one gross amount and tidy the column types."""
    query = (
        "SELECT coverage_no, reinsurance_ref, approved_flag, port_of_loading, gross_amount, currency_code "
        "FROM qnm.reinsurance_coverage WHERE gross_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_coverage_delta: %d rows', len(frame))
    return frame


def is_reinsurance_coverage_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance coverage recalculates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_coverage_period(conn, priority: int) -> pd.DataFrame:
    """Read the reinsurance coverage rows for one priority and tidy the column types."""
    query = (
        "SELECT coverage_no, reinsurance_ref, approved_flag, port_of_loading, gross_amount, currency_code "
        "FROM qnm.reinsurance_coverage WHERE priority = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_coverage_period: %d rows', len(frame))
    return frame


def load_reinsurance_coverage_period_2(conn, created_by: str) -> pd.DataFrame:
    """Read the reinsurance coverage rows for one created by and tidy the column types."""
    query = (
        "SELECT coverage_no, reinsurance_ref, approved_flag, port_of_loading, gross_amount, currency_code "
        "FROM qnm.reinsurance_coverage WHERE created_by = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_coverage_period_2: %d rows', len(frame))
    return frame


