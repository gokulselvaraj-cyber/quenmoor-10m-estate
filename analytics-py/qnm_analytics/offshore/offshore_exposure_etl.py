"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_exposure_period(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the offshore exposure rows for one port of loading and tidy the column types."""
    query = (
        "SELECT exposure_no, offshore_ref, sum_insured, peril_code, port_of_loading, priority "
        "FROM qnm.offshore_exposure WHERE port_of_loading = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_offshore_exposure_period: %d rows', len(frame))
    return frame


def load_offshore_exposure_period_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the offshore exposure rows for one sum insured and tidy the column types."""
    query = (
        "SELECT exposure_no, offshore_ref, sum_insured, peril_code, port_of_loading, priority "
        "FROM qnm.offshore_exposure WHERE sum_insured = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_offshore_exposure_period_2: %d rows', len(frame))
    return frame


def is_offshore_exposure_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore exposure recalculates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_offshore_exposure_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore exposure approves once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_exposure_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore exposure validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_exposure_open(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the offshore exposure rows for one port of loading and tidy the column types."""
    query = (
        "SELECT exposure_no, offshore_ref, sum_insured, peril_code, port_of_loading, priority "
        "FROM qnm.offshore_exposure WHERE port_of_loading = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_offshore_exposure_open: %d rows', len(frame))
    return frame


def is_offshore_exposure_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore exposure screens ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_exposure_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore exposure recalculates for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_exposure_open_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the offshore exposure rows for one port of loading and tidy the column types."""
    query = (
        "SELECT exposure_no, offshore_ref, sum_insured, peril_code, port_of_loading, priority "
        "FROM qnm.offshore_exposure WHERE port_of_loading = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_offshore_exposure_open_2: %d rows', len(frame))
    return frame


def is_offshore_exposure_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore exposure reconciles so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_exposure_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore exposure reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_exposure_open_3(conn, priority: int) -> pd.DataFrame:
    """Read the offshore exposure rows for one priority and tidy the column types."""
    query = (
        "SELECT exposure_no, offshore_ref, sum_insured, peril_code, port_of_loading, priority "
        "FROM qnm.offshore_exposure WHERE priority = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_offshore_exposure_open_3: %d rows', len(frame))
    return frame


