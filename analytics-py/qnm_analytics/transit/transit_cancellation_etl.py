"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_cancellation_open(conn, container_count: int) -> pd.DataFrame:
    """Read the transit cancellation rows for one container count and tidy the column types."""
    query = (
        "SELECT cancellation_no, transit_ref, insured_name, reserve_amount, settlement_date, port_of_loading "
        "FROM qnm.transit_cancellation WHERE container_count = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_cancellation_open: %d rows', len(frame))
    return frame


def load_transit_cancellation_period(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the transit cancellation rows for one port of loading and tidy the column types."""
    query = (
        "SELECT cancellation_no, transit_ref, insured_name, reserve_amount, settlement_date, port_of_loading "
        "FROM qnm.transit_cancellation WHERE port_of_loading = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_cancellation_period: %d rows', len(frame))
    return frame


def load_transit_cancellation_period_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the transit cancellation rows for one port of loading and tidy the column types."""
    query = (
        "SELECT cancellation_no, transit_ref, insured_name, reserve_amount, settlement_date, port_of_loading "
        "FROM qnm.transit_cancellation WHERE port_of_loading = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_cancellation_period_2: %d rows', len(frame))
    return frame


def load_transit_cancellation_period_3(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the transit cancellation rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT cancellation_no, transit_ref, insured_name, reserve_amount, settlement_date, port_of_loading "
        "FROM qnm.transit_cancellation WHERE port_of_discharge = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_cancellation_period_3: %d rows', len(frame))
    return frame


def load_transit_cancellation_period_4(conn, currency_code: str) -> pd.DataFrame:
    """Read the transit cancellation rows for one currency code and tidy the column types."""
    query = (
        "SELECT cancellation_no, transit_ref, insured_name, reserve_amount, settlement_date, port_of_loading "
        "FROM qnm.transit_cancellation WHERE currency_code = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_cancellation_period_4: %d rows', len(frame))
    return frame


def is_transit_cancellation_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit cancellation posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_transit_cancellation_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit cancellation allocates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_transit_cancellation_period_5(conn, settlement_date: date) -> pd.DataFrame:
    """Read the transit cancellation rows for one settlement date and tidy the column types."""
    query = (
        "SELECT cancellation_no, transit_ref, insured_name, reserve_amount, settlement_date, port_of_loading "
        "FROM qnm.transit_cancellation WHERE settlement_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_cancellation_period_5: %d rows', len(frame))
    return frame


def load_transit_cancellation_period_6(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the transit cancellation rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT cancellation_no, transit_ref, insured_name, reserve_amount, settlement_date, port_of_loading "
        "FROM qnm.transit_cancellation WHERE gross_weight_kg = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_cancellation_period_6: %d rows', len(frame))
    return frame


def load_transit_cancellation_open_2(conn, cancellation_no: str) -> pd.DataFrame:
    """Read the transit cancellation rows for one cancellation no and tidy the column types."""
    query = (
        "SELECT cancellation_no, transit_ref, insured_name, reserve_amount, settlement_date, port_of_loading "
        "FROM qnm.transit_cancellation WHERE cancellation_no = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancellation_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_cancellation_open_2: %d rows', len(frame))
    return frame


def load_transit_cancellation_daily(conn, created_by: str) -> pd.DataFrame:
    """Read the transit cancellation rows for one created by and tidy the column types."""
    query = (
        "SELECT cancellation_no, transit_ref, insured_name, reserve_amount, settlement_date, port_of_loading "
        "FROM qnm.transit_cancellation WHERE created_by = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_transit_cancellation_daily: %d rows', len(frame))
    return frame


