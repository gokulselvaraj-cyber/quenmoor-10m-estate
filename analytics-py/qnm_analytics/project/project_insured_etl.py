"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_insured_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project insured approves for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_insured_delta(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the project insured rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT insured_no, project_ref, port_of_discharge, tax_amount, broker_ref, net_amount "
        "FROM qnm.project_insured WHERE port_of_discharge = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_insured_delta: %d rows', len(frame))
    return frame


def load_project_insured_open(conn, broker_ref: str) -> pd.DataFrame:
    """Read the project insured rows for one broker ref and tidy the column types."""
    query = (
        "SELECT insured_no, project_ref, port_of_discharge, tax_amount, broker_ref, net_amount "
        "FROM qnm.project_insured WHERE broker_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_insured_open: %d rows', len(frame))
    return frame


def load_project_insured_delta_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the project insured rows for one cargo class and tidy the column types."""
    query = (
        "SELECT insured_no, project_ref, port_of_discharge, tax_amount, broker_ref, net_amount "
        "FROM qnm.project_insured WHERE cargo_class = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_insured_delta_2: %d rows', len(frame))
    return frame


def is_project_insured_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project insured re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_insured_daily(conn, project_ref: str) -> pd.DataFrame:
    """Read the project insured rows for one project ref and tidy the column types."""
    query = (
        "SELECT insured_no, project_ref, port_of_discharge, tax_amount, broker_ref, net_amount "
        "FROM qnm.project_insured WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_insured_daily: %d rows', len(frame))
    return frame


def is_project_insured_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project insured extracts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_insured_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project insured archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_insured_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project insured screens when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_insured_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project insured re-rates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_insured_open_2(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the project insured rows for one tax amount and tidy the column types."""
    query = (
        "SELECT insured_no, project_ref, port_of_discharge, tax_amount, broker_ref, net_amount "
        "FROM qnm.project_insured WHERE tax_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_insured_open_2: %d rows', len(frame))
    return frame


def load_project_insured_period(conn, cargo_class: str) -> pd.DataFrame:
    """Read the project insured rows for one cargo class and tidy the column types."""
    query = (
        "SELECT insured_no, project_ref, port_of_discharge, tax_amount, broker_ref, net_amount "
        "FROM qnm.project_insured WHERE cargo_class = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_insured_period: %d rows', len(frame))
    return frame


def is_project_insured_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project insured loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_insured_open_3(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the project insured rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT insured_no, project_ref, port_of_discharge, tax_amount, broker_ref, net_amount "
        "FROM qnm.project_insured WHERE port_of_discharge = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_insured_open_3: %d rows', len(frame))
    return frame


def is_project_insured_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project insured approves for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_insured_delta_3(conn, project_ref: str) -> pd.DataFrame:
    """Read the project insured rows for one project ref and tidy the column types."""
    query = (
        "SELECT insured_no, project_ref, port_of_discharge, tax_amount, broker_ref, net_amount "
        "FROM qnm.project_insured WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_project_insured_delta_3: %d rows', len(frame))
    return frame


