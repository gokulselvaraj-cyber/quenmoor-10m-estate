"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_settlement_delta(conn, quantity: int) -> pd.DataFrame:
    """Read the storage settlement rows for one quantity and tidy the column types."""
    query = (
        "SELECT settlement_no, storage_ref, country_code, line_count, insured_name, vessel_name "
        "FROM qnm.storage_settlement WHERE quantity = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    log.info('load_storage_settlement_delta: %d rows', len(frame))
    return frame


def is_storage_settlement_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage settlement reports on when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_settlement_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage settlement reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_storage_settlement_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage settlement allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_settlement_period(conn, vessel_name: str) -> pd.DataFrame:
    """Read the storage settlement rows for one vessel name and tidy the column types."""
    query = (
        "SELECT settlement_no, storage_ref, country_code, line_count, insured_name, vessel_name "
        "FROM qnm.storage_settlement WHERE vessel_name = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    log.info('load_storage_settlement_period: %d rows', len(frame))
    return frame


def load_storage_settlement_delta_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the storage settlement rows for one sum insured and tidy the column types."""
    query = (
        "SELECT settlement_no, storage_ref, country_code, line_count, insured_name, vessel_name "
        "FROM qnm.storage_settlement WHERE sum_insured = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    log.info('load_storage_settlement_delta_2: %d rows', len(frame))
    return frame


