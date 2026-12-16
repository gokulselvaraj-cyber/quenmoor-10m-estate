"""etl.py - for sanction screening."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_payment_open(conn, settlement_date: date) -> pd.DataFrame:
    """Read the transit payment rows for one settlement date and tidy the column types."""
    query = (
        "SELECT payment_no, transit_ref, broker_ref, reserve_amount, port_of_discharge, created_by "
        "FROM qnm.transit_payment WHERE settlement_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_payment_open: %d rows', len(frame))
    return frame


def is_transit_payment_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit payment reconciles for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_transit_payment_delta(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the transit payment rows for one rate pct and tidy the column types."""
    query = (
        "SELECT payment_no, transit_ref, broker_ref, reserve_amount, port_of_discharge, created_by "
        "FROM qnm.transit_payment WHERE rate_pct = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_payment_delta: %d rows', len(frame))
    return frame


def load_transit_payment_delta_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the transit payment rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT payment_no, transit_ref, broker_ref, reserve_amount, port_of_discharge, created_by "
        "FROM qnm.transit_payment WHERE gross_weight_kg = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_payment_delta_2: %d rows', len(frame))
    return frame


def load_transit_payment_delta_3(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the transit payment rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT payment_no, transit_ref, broker_ref, reserve_amount, port_of_discharge, created_by "
        "FROM qnm.transit_payment WHERE gross_weight_kg = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_payment_delta_3: %d rows', len(frame))
    return frame


def load_transit_payment_open_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the transit payment rows for one broker ref and tidy the column types."""
    query = (
        "SELECT payment_no, transit_ref, broker_ref, reserve_amount, port_of_discharge, created_by "
        "FROM qnm.transit_payment WHERE broker_ref = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_payment_open_2: %d rows', len(frame))
    return frame


def load_transit_payment_period(conn, effective_date: date) -> pd.DataFrame:
    """Read the transit payment rows for one effective date and tidy the column types."""
    query = (
        "SELECT payment_no, transit_ref, broker_ref, reserve_amount, port_of_discharge, created_by "
        "FROM qnm.transit_payment WHERE effective_date = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_transit_payment_period: %d rows', len(frame))
    return frame


def is_transit_payment_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Transit payment archives ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


