"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_surveyor_period(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the reinsurance surveyor rows for one port of loading and tidy the column types."""
    query = (
        "SELECT surveyor_no, reinsurance_ref, port_of_loading, priority, deductible_amount, net_amount "
        "FROM qnm.reinsurance_surveyor WHERE port_of_loading = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_surveyor_period: %d rows', len(frame))
    return frame


def load_reinsurance_surveyor_period_2(conn, status_code: str) -> pd.DataFrame:
    """Read the reinsurance surveyor rows for one status code and tidy the column types."""
    query = (
        "SELECT surveyor_no, reinsurance_ref, port_of_loading, priority, deductible_amount, net_amount "
        "FROM qnm.reinsurance_surveyor WHERE status_code = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_surveyor_period_2: %d rows', len(frame))
    return frame


def load_reinsurance_surveyor_period_3(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance surveyor rows for one net amount and tidy the column types."""
    query = (
        "SELECT surveyor_no, reinsurance_ref, port_of_loading, priority, deductible_amount, net_amount "
        "FROM qnm.reinsurance_surveyor WHERE net_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_surveyor_period_3: %d rows', len(frame))
    return frame


def is_reinsurance_surveyor_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance surveyor reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


