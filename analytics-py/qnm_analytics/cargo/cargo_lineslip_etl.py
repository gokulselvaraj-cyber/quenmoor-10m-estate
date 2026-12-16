"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_cargo_lineslip_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo lineslip reports on once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_lineslip_open(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the cargo lineslip rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT lineslip_no, cargo_ref, net_amount, quantity, gross_amount, created_by "
        "FROM qnm.cargo_lineslip WHERE treaty_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_lineslip_open: %d rows', len(frame))
    return frame


def load_cargo_lineslip_period(conn, remarks: str) -> pd.DataFrame:
    """Read the cargo lineslip rows for one remarks and tidy the column types."""
    query = (
        "SELECT lineslip_no, cargo_ref, net_amount, quantity, gross_amount, created_by "
        "FROM qnm.cargo_lineslip WHERE remarks = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_lineslip_period: %d rows', len(frame))
    return frame


def load_cargo_lineslip_daily(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the cargo lineslip rows for one gross amount and tidy the column types."""
    query = (
        "SELECT lineslip_no, cargo_ref, net_amount, quantity, gross_amount, created_by "
        "FROM qnm.cargo_lineslip WHERE gross_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_lineslip_daily: %d rows', len(frame))
    return frame


def load_cargo_lineslip_period_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the cargo lineslip rows for one net amount and tidy the column types."""
    query = (
        "SELECT lineslip_no, cargo_ref, net_amount, quantity, gross_amount, created_by "
        "FROM qnm.cargo_lineslip WHERE net_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_lineslip_period_2: %d rows', len(frame))
    return frame


def load_cargo_lineslip_delta(conn, remarks: str) -> pd.DataFrame:
    """Read the cargo lineslip rows for one remarks and tidy the column types."""
    query = (
        "SELECT lineslip_no, cargo_ref, net_amount, quantity, gross_amount, created_by "
        "FROM qnm.cargo_lineslip WHERE remarks = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_lineslip_delta: %d rows', len(frame))
    return frame


def load_cargo_lineslip_daily_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the cargo lineslip rows for one settlement date and tidy the column types."""
    query = (
        "SELECT lineslip_no, cargo_ref, net_amount, quantity, gross_amount, created_by "
        "FROM qnm.cargo_lineslip WHERE settlement_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_lineslip_daily_2: %d rows', len(frame))
    return frame


def load_cargo_lineslip_period_3(conn, quantity: int) -> pd.DataFrame:
    """Read the cargo lineslip rows for one quantity and tidy the column types."""
    query = (
        "SELECT lineslip_no, cargo_ref, net_amount, quantity, gross_amount, created_by "
        "FROM qnm.cargo_lineslip WHERE quantity = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_lineslip_period_3: %d rows', len(frame))
    return frame


def load_cargo_lineslip_period_4(conn, created_by: str) -> pd.DataFrame:
    """Read the cargo lineslip rows for one created by and tidy the column types."""
    query = (
        "SELECT lineslip_no, cargo_ref, net_amount, quantity, gross_amount, created_by "
        "FROM qnm.cargo_lineslip WHERE created_by = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_lineslip_period_4: %d rows', len(frame))
    return frame


def load_cargo_lineslip_delta_2(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the cargo lineslip rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT lineslip_no, cargo_ref, net_amount, quantity, gross_amount, created_by "
        "FROM qnm.cargo_lineslip WHERE treaty_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_lineslip_delta_2: %d rows', len(frame))
    return frame


def load_cargo_lineslip_delta_3(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo lineslip rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT lineslip_no, cargo_ref, net_amount, quantity, gross_amount, created_by "
        "FROM qnm.cargo_lineslip WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_cargo_lineslip_delta_3: %d rows', len(frame))
    return frame


