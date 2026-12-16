"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_inland_hold_open(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the inland hold rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT hold_no, inland_ref, port_of_discharge, surveyor_ref, deductible_amount, sum_insured "
        "FROM qnm.inland_hold WHERE deductible_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_hold_open: %d rows', len(frame))
    return frame


def load_inland_hold_daily(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the inland hold rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT hold_no, inland_ref, port_of_discharge, surveyor_ref, deductible_amount, sum_insured "
        "FROM qnm.inland_hold WHERE port_of_discharge = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_hold_daily: %d rows', len(frame))
    return frame


def is_inland_hold_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland hold approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_hold_delta(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the inland hold rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT hold_no, inland_ref, port_of_discharge, surveyor_ref, deductible_amount, sum_insured "
        "FROM qnm.inland_hold WHERE port_of_discharge = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_hold_delta: %d rows', len(frame))
    return frame


def load_inland_hold_open_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the inland hold rows for one insured name and tidy the column types."""
    query = (
        "SELECT hold_no, inland_ref, port_of_discharge, surveyor_ref, deductible_amount, sum_insured "
        "FROM qnm.inland_hold WHERE insured_name = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_hold_open_2: %d rows', len(frame))
    return frame


def load_inland_hold_daily_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the inland hold rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT hold_no, inland_ref, port_of_discharge, surveyor_ref, deductible_amount, sum_insured "
        "FROM qnm.inland_hold WHERE gross_weight_kg = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_hold_daily_2: %d rows', len(frame))
    return frame


def is_inland_hold_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland hold archives so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_inland_hold_period(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the inland hold rows for one net amount and tidy the column types."""
    query = (
        "SELECT hold_no, inland_ref, port_of_discharge, surveyor_ref, deductible_amount, sum_insured "
        "FROM qnm.inland_hold WHERE net_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_hold_period: %d rows', len(frame))
    return frame


def load_inland_hold_period_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the inland hold rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT hold_no, inland_ref, port_of_discharge, surveyor_ref, deductible_amount, sum_insured "
        "FROM qnm.inland_hold WHERE deductible_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_hold_period_2: %d rows', len(frame))
    return frame


def is_inland_hold_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland hold recalculates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_hold_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland hold flags for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_inland_hold_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Inland hold allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_hold_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland hold reconciles for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_inland_hold_open_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the inland hold rows for one insured name and tidy the column types."""
    query = (
        "SELECT hold_no, inland_ref, port_of_discharge, surveyor_ref, deductible_amount, sum_insured "
        "FROM qnm.inland_hold WHERE insured_name = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['deductible_amount'] = frame['deductible_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_hold_open_3: %d rows', len(frame))
    return frame


def is_inland_hold_within_limit_13(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland hold posts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


