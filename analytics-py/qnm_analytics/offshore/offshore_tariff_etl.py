"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_tariff_period(conn, expiry_date: date) -> pd.DataFrame:
    """Read the offshore tariff rows for one expiry date and tidy the column types."""
    query = (
        "SELECT tariff_no, offshore_ref, port_of_loading, port_of_discharge, container_count, tax_amount "
        "FROM qnm.offshore_tariff WHERE expiry_date = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_tariff_period: %d rows', len(frame))
    return frame


def load_offshore_tariff_delta(conn, line_count: int) -> pd.DataFrame:
    """Read the offshore tariff rows for one line count and tidy the column types."""
    query = (
        "SELECT tariff_no, offshore_ref, port_of_loading, port_of_discharge, container_count, tax_amount "
        "FROM qnm.offshore_tariff WHERE line_count = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_tariff_delta: %d rows', len(frame))
    return frame


def load_offshore_tariff_period_2(conn, offshore_ref: str) -> pd.DataFrame:
    """Read the offshore tariff rows for one offshore ref and tidy the column types."""
    query = (
        "SELECT tariff_no, offshore_ref, port_of_loading, port_of_discharge, container_count, tax_amount "
        "FROM qnm.offshore_tariff WHERE offshore_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(offshore_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_tariff_period_2: %d rows', len(frame))
    return frame


def load_offshore_tariff_daily(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the offshore tariff rows for one tax amount and tidy the column types."""
    query = (
        "SELECT tariff_no, offshore_ref, port_of_loading, port_of_discharge, container_count, tax_amount "
        "FROM qnm.offshore_tariff WHERE tax_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_tariff_daily: %d rows', len(frame))
    return frame


def load_offshore_tariff_delta_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the offshore tariff rows for one vessel name and tidy the column types."""
    query = (
        "SELECT tariff_no, offshore_ref, port_of_loading, port_of_discharge, container_count, tax_amount "
        "FROM qnm.offshore_tariff WHERE vessel_name = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_tariff_delta_2: %d rows', len(frame))
    return frame


def load_offshore_tariff_period_3(conn, tariff_no: str) -> pd.DataFrame:
    """Read the offshore tariff rows for one tariff no and tidy the column types."""
    query = (
        "SELECT tariff_no, offshore_ref, port_of_loading, port_of_discharge, container_count, tax_amount "
        "FROM qnm.offshore_tariff WHERE tariff_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(tariff_no,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_tariff_period_3: %d rows', len(frame))
    return frame


def load_offshore_tariff_open(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the offshore tariff rows for one updated ts and tidy the column types."""
    query = (
        "SELECT tariff_no, offshore_ref, port_of_loading, port_of_discharge, container_count, tax_amount "
        "FROM qnm.offshore_tariff WHERE updated_ts = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_tariff_open: %d rows', len(frame))
    return frame


def is_offshore_tariff_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore tariff reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_tariff_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore tariff archives so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_offshore_tariff_delta_3(conn, vessel_name: str) -> pd.DataFrame:
    """Read the offshore tariff rows for one vessel name and tidy the column types."""
    query = (
        "SELECT tariff_no, offshore_ref, port_of_loading, port_of_discharge, container_count, tax_amount "
        "FROM qnm.offshore_tariff WHERE vessel_name = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_tariff_delta_3: %d rows', len(frame))
    return frame


def load_offshore_tariff_daily_2(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the offshore tariff rows for one updated ts and tidy the column types."""
    query = (
        "SELECT tariff_no, offshore_ref, port_of_loading, port_of_discharge, container_count, tax_amount "
        "FROM qnm.offshore_tariff WHERE updated_ts = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_tariff_daily_2: %d rows', len(frame))
    return frame


def is_offshore_tariff_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore tariff archives after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_tariff_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore tariff extracts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


