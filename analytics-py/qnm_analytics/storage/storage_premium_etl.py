"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_storage_premium_open(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the storage premium rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT premium_no, storage_ref, remarks, quantity, gross_weight_kg, container_count "
        "FROM qnm.storage_premium WHERE port_of_discharge = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_premium_open: %d rows', len(frame))
    return frame


def is_storage_premium_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Storage premium validates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_storage_premium_daily(conn, remarks: str) -> pd.DataFrame:
    """Read the storage premium rows for one remarks and tidy the column types."""
    query = (
        "SELECT premium_no, storage_ref, remarks, quantity, gross_weight_kg, container_count "
        "FROM qnm.storage_premium WHERE remarks = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_premium_daily: %d rows', len(frame))
    return frame


def load_storage_premium_period(conn, premium_no: str) -> pd.DataFrame:
    """Read the storage premium rows for one premium no and tidy the column types."""
    query = (
        "SELECT premium_no, storage_ref, remarks, quantity, gross_weight_kg, container_count "
        "FROM qnm.storage_premium WHERE premium_no = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(premium_no,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_premium_period: %d rows', len(frame))
    return frame


def load_storage_premium_daily_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the storage premium rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT premium_no, storage_ref, remarks, quantity, gross_weight_kg, container_count "
        "FROM qnm.storage_premium WHERE port_of_discharge = %s ORDER BY storage_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_storage_premium_daily_2: %d rows', len(frame))
    return frame


def is_storage_premium_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Storage premium recalculates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_storage_premium_within_appetite(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Storage premium recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


