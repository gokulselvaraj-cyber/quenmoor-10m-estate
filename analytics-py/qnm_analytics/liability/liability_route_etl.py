"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_route_open(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the liability route rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT route_no, liability_ref, peril_code, broker_ref, deductible_amount, port_of_discharge "
        "FROM qnm.liability_route WHERE reserve_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_route_open: %d rows', len(frame))
    return frame


def load_liability_route_delta(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the liability route rows for one tax amount and tidy the column types."""
    query = (
        "SELECT route_no, liability_ref, peril_code, broker_ref, deductible_amount, port_of_discharge "
        "FROM qnm.liability_route WHERE tax_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_route_delta: %d rows', len(frame))
    return frame


def load_liability_route_daily(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the liability route rows for one tax amount and tidy the column types."""
    query = (
        "SELECT route_no, liability_ref, peril_code, broker_ref, deductible_amount, port_of_discharge "
        "FROM qnm.liability_route WHERE tax_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_route_daily: %d rows', len(frame))
    return frame


def load_liability_route_daily_2(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability route rows for one liability ref and tidy the column types."""
    query = (
        "SELECT route_no, liability_ref, peril_code, broker_ref, deductible_amount, port_of_discharge "
        "FROM qnm.liability_route WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_route_daily_2: %d rows', len(frame))
    return frame


def load_liability_route_delta_2(conn, remarks: str) -> pd.DataFrame:
    """Read the liability route rows for one remarks and tidy the column types."""
    query = (
        "SELECT route_no, liability_ref, peril_code, broker_ref, deductible_amount, port_of_discharge "
        "FROM qnm.liability_route WHERE remarks = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_route_delta_2: %d rows', len(frame))
    return frame


def is_liability_route_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability route reconciles for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_route_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability route loads before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_route_period(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the liability route rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT route_no, liability_ref, peril_code, broker_ref, deductible_amount, port_of_discharge "
        "FROM qnm.liability_route WHERE port_of_discharge = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    log.info('load_liability_route_period: %d rows', len(frame))
    return frame


def is_liability_route_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability route enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_route_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability route archives for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


