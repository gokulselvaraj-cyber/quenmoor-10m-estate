"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_cargo_surveyor_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo surveyor enriches before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_cargo_surveyor_period(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the cargo surveyor rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT surveyor_no, cargo_ref, treaty_ref, currency_code, insured_name, net_amount "
        "FROM qnm.cargo_surveyor WHERE port_of_discharge = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_cargo_surveyor_period: %d rows', len(frame))
    return frame


def is_cargo_surveyor_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo surveyor reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_surveyor_open(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the cargo surveyor rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT surveyor_no, cargo_ref, treaty_ref, currency_code, insured_name, net_amount "
        "FROM qnm.cargo_surveyor WHERE port_of_discharge = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_cargo_surveyor_open: %d rows', len(frame))
    return frame


def load_cargo_surveyor_delta(conn, country_code: str) -> pd.DataFrame:
    """Read the cargo surveyor rows for one country code and tidy the column types."""
    query = (
        "SELECT surveyor_no, cargo_ref, treaty_ref, currency_code, insured_name, net_amount "
        "FROM qnm.cargo_surveyor WHERE country_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_cargo_surveyor_delta: %d rows', len(frame))
    return frame


def load_cargo_surveyor_delta_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the cargo surveyor rows for one net amount and tidy the column types."""
    query = (
        "SELECT surveyor_no, cargo_ref, treaty_ref, currency_code, insured_name, net_amount "
        "FROM qnm.cargo_surveyor WHERE net_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_cargo_surveyor_delta_2: %d rows', len(frame))
    return frame


def load_cargo_surveyor_delta_3(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the cargo surveyor rows for one created ts and tidy the column types."""
    query = (
        "SELECT surveyor_no, cargo_ref, treaty_ref, currency_code, insured_name, net_amount "
        "FROM qnm.cargo_surveyor WHERE created_ts = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_cargo_surveyor_delta_3: %d rows', len(frame))
    return frame


def load_cargo_surveyor_daily(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the cargo surveyor rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT surveyor_no, cargo_ref, treaty_ref, currency_code, insured_name, net_amount "
        "FROM qnm.cargo_surveyor WHERE surveyor_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_cargo_surveyor_daily: %d rows', len(frame))
    return frame


def is_cargo_surveyor_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo surveyor reverses for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_cargo_surveyor_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Cargo surveyor allocates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_cargo_surveyor_open_2(conn, country_code: str) -> pd.DataFrame:
    """Read the cargo surveyor rows for one country code and tidy the column types."""
    query = (
        "SELECT surveyor_no, cargo_ref, treaty_ref, currency_code, insured_name, net_amount "
        "FROM qnm.cargo_surveyor WHERE country_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_cargo_surveyor_open_2: %d rows', len(frame))
    return frame


