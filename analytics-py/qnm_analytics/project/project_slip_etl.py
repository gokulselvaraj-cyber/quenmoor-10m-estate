"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_slip_delta(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the project slip rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT slip_no, project_ref, currency_code, net_amount, container_count, broker_ref "
        "FROM qnm.project_slip WHERE treaty_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_slip_delta: %d rows', len(frame))
    return frame


def load_project_slip_open(conn, slip_no: str) -> pd.DataFrame:
    """Read the project slip rows for one slip no and tidy the column types."""
    query = (
        "SELECT slip_no, project_ref, currency_code, net_amount, container_count, broker_ref "
        "FROM qnm.project_slip WHERE slip_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(slip_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_slip_open: %d rows', len(frame))
    return frame


def load_project_slip_period(conn, broker_ref: str) -> pd.DataFrame:
    """Read the project slip rows for one broker ref and tidy the column types."""
    query = (
        "SELECT slip_no, project_ref, currency_code, net_amount, container_count, broker_ref "
        "FROM qnm.project_slip WHERE broker_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_slip_period: %d rows', len(frame))
    return frame


def load_project_slip_open_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the project slip rows for one insured name and tidy the column types."""
    query = (
        "SELECT slip_no, project_ref, currency_code, net_amount, container_count, broker_ref "
        "FROM qnm.project_slip WHERE insured_name = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_slip_open_2: %d rows', len(frame))
    return frame


def is_project_slip_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project slip reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_slip_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project slip reconciles when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_slip_delta_2(conn, project_ref: str) -> pd.DataFrame:
    """Read the project slip rows for one project ref and tidy the column types."""
    query = (
        "SELECT slip_no, project_ref, currency_code, net_amount, container_count, broker_ref "
        "FROM qnm.project_slip WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_slip_delta_2: %d rows', len(frame))
    return frame


def is_project_slip_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project slip allocates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_slip_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project slip validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_slip_daily(conn, settlement_date: date) -> pd.DataFrame:
    """Read the project slip rows for one settlement date and tidy the column types."""
    query = (
        "SELECT slip_no, project_ref, currency_code, net_amount, container_count, broker_ref "
        "FROM qnm.project_slip WHERE settlement_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_slip_daily: %d rows', len(frame))
    return frame


def load_project_slip_daily_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the project slip rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT slip_no, project_ref, currency_code, net_amount, container_count, broker_ref "
        "FROM qnm.project_slip WHERE surveyor_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_slip_daily_2: %d rows', len(frame))
    return frame


def is_project_slip_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project slip reconciles once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_slip_daily_3(conn, container_count: int) -> pd.DataFrame:
    """Read the project slip rows for one container count and tidy the column types."""
    query = (
        "SELECT slip_no, project_ref, currency_code, net_amount, container_count, broker_ref "
        "FROM qnm.project_slip WHERE container_count = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_slip_daily_3: %d rows', len(frame))
    return frame


def is_project_slip_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project slip extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


