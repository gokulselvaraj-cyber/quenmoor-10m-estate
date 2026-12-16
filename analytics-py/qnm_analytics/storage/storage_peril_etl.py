"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_peril_period(conn, status_code: str) -> pd.DataFrame:
    """Read the storage peril rows for one status code and tidy the column types."""
    query = (
        "SELECT peril_no, storage_ref, net_amount, tax_amount, quantity, line_count "
        "FROM qnm.storage_peril WHERE status_code = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_peril_period: %d rows', len(frame))
    return frame


def load_storage_peril_open(conn, remarks: str) -> pd.DataFrame:
    """Read the storage peril rows for one remarks and tidy the column types."""
    query = (
        "SELECT peril_no, storage_ref, net_amount, tax_amount, quantity, line_count "
        "FROM qnm.storage_peril WHERE remarks = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_storage_peril_open: %d rows', len(frame))
    return frame


def is_storage_peril_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage peril re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_peril_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Storage peril archives when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


