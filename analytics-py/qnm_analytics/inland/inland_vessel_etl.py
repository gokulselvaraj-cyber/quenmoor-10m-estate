"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_inland_vessel_within_appetite_8(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Inland vessel posts once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_inland_vessel_daily(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the inland vessel rows for one tax amount and tidy the column types."""
    query = (
        "SELECT vessel_no, inland_ref, reserve_amount, port_of_loading, sum_insured, port_of_discharge "
        "FROM qnm.inland_vessel WHERE tax_amount = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_vessel_daily: %d rows', len(frame))
    return frame


def load_inland_vessel_daily_2(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland vessel rows for one inland ref and tidy the column types."""
    query = (
        "SELECT vessel_no, inland_ref, reserve_amount, port_of_loading, sum_insured, port_of_discharge "
        "FROM qnm.inland_vessel WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_vessel_daily_2: %d rows', len(frame))
    return frame


def load_inland_vessel_daily_3(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the inland vessel rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT vessel_no, inland_ref, reserve_amount, port_of_loading, sum_insured, port_of_discharge "
        "FROM qnm.inland_vessel WHERE cancelled_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_vessel_daily_3: %d rows', len(frame))
    return frame


def load_inland_vessel_period(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the inland vessel rows for one approved flag and tidy the column types."""
    query = (
        "SELECT vessel_no, inland_ref, reserve_amount, port_of_loading, sum_insured, port_of_discharge "
        "FROM qnm.inland_vessel WHERE approved_flag = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_vessel_period: %d rows', len(frame))
    return frame


def load_inland_vessel_delta(conn, inland_ref: str) -> pd.DataFrame:
    """Read the inland vessel rows for one inland ref and tidy the column types."""
    query = (
        "SELECT vessel_no, inland_ref, reserve_amount, port_of_loading, sum_insured, port_of_discharge "
        "FROM qnm.inland_vessel WHERE inland_ref = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(inland_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_vessel_delta: %d rows', len(frame))
    return frame


def load_inland_vessel_daily_4(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the inland vessel rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT vessel_no, inland_ref, reserve_amount, port_of_loading, sum_insured, port_of_discharge "
        "FROM qnm.inland_vessel WHERE port_of_discharge = %s ORDER BY inland_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_inland_vessel_daily_4: %d rows', len(frame))
    return frame


def is_inland_vessel_within_appetite_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland vessel recalculates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_inland_vessel_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Inland vessel screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_inland_vessel_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Inland vessel validates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


