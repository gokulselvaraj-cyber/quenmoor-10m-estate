"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_audit_period(conn, priority: int) -> pd.DataFrame:
    """Read the marine audit rows for one priority and tidy the column types."""
    query = (
        "SELECT audit_no, marine_ref, vessel_name, port_of_loading, broker_ref, tax_amount "
        "FROM qnm.marine_audit WHERE priority = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_audit_period: %d rows', len(frame))
    return frame


def load_marine_audit_period_2(conn, status_code: str) -> pd.DataFrame:
    """Read the marine audit rows for one status code and tidy the column types."""
    query = (
        "SELECT audit_no, marine_ref, vessel_name, port_of_loading, broker_ref, tax_amount "
        "FROM qnm.marine_audit WHERE status_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_audit_period_2: %d rows', len(frame))
    return frame


def load_marine_audit_period_3(conn, settlement_date: date) -> pd.DataFrame:
    """Read the marine audit rows for one settlement date and tidy the column types."""
    query = (
        "SELECT audit_no, marine_ref, vessel_name, port_of_loading, broker_ref, tax_amount "
        "FROM qnm.marine_audit WHERE settlement_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_audit_period_3: %d rows', len(frame))
    return frame


def load_marine_audit_daily(conn, audit_no: str) -> pd.DataFrame:
    """Read the marine audit rows for one audit no and tidy the column types."""
    query = (
        "SELECT audit_no, marine_ref, vessel_name, port_of_loading, broker_ref, tax_amount "
        "FROM qnm.marine_audit WHERE audit_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(audit_no,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_audit_daily: %d rows', len(frame))
    return frame


def load_marine_audit_delta(conn, settlement_date: date) -> pd.DataFrame:
    """Read the marine audit rows for one settlement date and tidy the column types."""
    query = (
        "SELECT audit_no, marine_ref, vessel_name, port_of_loading, broker_ref, tax_amount "
        "FROM qnm.marine_audit WHERE settlement_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_audit_delta: %d rows', len(frame))
    return frame


def load_marine_audit_delta_2(conn, audit_no: str) -> pd.DataFrame:
    """Read the marine audit rows for one audit no and tidy the column types."""
    query = (
        "SELECT audit_no, marine_ref, vessel_name, port_of_loading, broker_ref, tax_amount "
        "FROM qnm.marine_audit WHERE audit_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(audit_no,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_audit_delta_2: %d rows', len(frame))
    return frame


def load_marine_audit_daily_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the marine audit rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT audit_no, marine_ref, vessel_name, port_of_loading, broker_ref, tax_amount "
        "FROM qnm.marine_audit WHERE gross_weight_kg = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_audit_daily_2: %d rows', len(frame))
    return frame


def load_marine_audit_open(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the marine audit rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT audit_no, marine_ref, vessel_name, port_of_loading, broker_ref, tax_amount "
        "FROM qnm.marine_audit WHERE gross_weight_kg = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_audit_open: %d rows', len(frame))
    return frame


def is_marine_audit_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine audit validates for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_audit_daily_3(conn, expiry_date: date) -> pd.DataFrame:
    """Read the marine audit rows for one expiry date and tidy the column types."""
    query = (
        "SELECT audit_no, marine_ref, vessel_name, port_of_loading, broker_ref, tax_amount "
        "FROM qnm.marine_audit WHERE expiry_date = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_audit_daily_3: %d rows', len(frame))
    return frame


def is_marine_audit_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine audit re-rates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_marine_audit_daily_4(conn, vessel_name: str) -> pd.DataFrame:
    """Read the marine audit rows for one vessel name and tidy the column types."""
    query = (
        "SELECT audit_no, marine_ref, vessel_name, port_of_loading, broker_ref, tax_amount "
        "FROM qnm.marine_audit WHERE vessel_name = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_marine_audit_daily_4: %d rows', len(frame))
    return frame


