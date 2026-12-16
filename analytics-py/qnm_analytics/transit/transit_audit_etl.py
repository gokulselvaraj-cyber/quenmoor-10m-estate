"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_transit_audit_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit audit loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_audit_daily(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the transit audit rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT audit_no, transit_ref, cancelled_flag, broker_ref, sum_insured, surveyor_ref "
        "FROM qnm.transit_audit WHERE cancelled_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_audit_daily: %d rows', len(frame))
    return frame


def load_transit_audit_open(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the transit audit rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT audit_no, transit_ref, cancelled_flag, broker_ref, sum_insured, surveyor_ref "
        "FROM qnm.transit_audit WHERE cancelled_flag = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_audit_open: %d rows', len(frame))
    return frame


def load_transit_audit_period(conn, transit_ref: str) -> pd.DataFrame:
    """Read the transit audit rows for one transit ref and tidy the column types."""
    query = (
        "SELECT audit_no, transit_ref, cancelled_flag, broker_ref, sum_insured, surveyor_ref "
        "FROM qnm.transit_audit WHERE transit_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(transit_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_audit_period: %d rows', len(frame))
    return frame


def load_transit_audit_delta(conn, vessel_name: str) -> pd.DataFrame:
    """Read the transit audit rows for one vessel name and tidy the column types."""
    query = (
        "SELECT audit_no, transit_ref, cancelled_flag, broker_ref, sum_insured, surveyor_ref "
        "FROM qnm.transit_audit WHERE vessel_name = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_audit_delta: %d rows', len(frame))
    return frame


def is_transit_audit_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Transit audit re-rates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_transit_audit_daily_2(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the transit audit rows for one rate pct and tidy the column types."""
    query = (
        "SELECT audit_no, transit_ref, cancelled_flag, broker_ref, sum_insured, surveyor_ref "
        "FROM qnm.transit_audit WHERE rate_pct = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_audit_daily_2: %d rows', len(frame))
    return frame


def load_transit_audit_period_2(conn, created_by: str) -> pd.DataFrame:
    """Read the transit audit rows for one created by and tidy the column types."""
    query = (
        "SELECT audit_no, transit_ref, cancelled_flag, broker_ref, sum_insured, surveyor_ref "
        "FROM qnm.transit_audit WHERE created_by = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_audit_period_2: %d rows', len(frame))
    return frame


