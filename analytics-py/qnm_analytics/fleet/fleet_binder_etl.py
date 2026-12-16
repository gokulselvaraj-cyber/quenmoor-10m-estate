"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_fleet_binder_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Fleet binder validates so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_binder_delta(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the fleet binder rows for one sum insured and tidy the column types."""
    query = (
        "SELECT binder_no, fleet_ref, quantity, settlement_date, sum_insured, broker_ref "
        "FROM qnm.fleet_binder WHERE sum_insured = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_binder_delta: %d rows', len(frame))
    return frame


def load_fleet_binder_delta_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the fleet binder rows for one settlement date and tidy the column types."""
    query = (
        "SELECT binder_no, fleet_ref, quantity, settlement_date, sum_insured, broker_ref "
        "FROM qnm.fleet_binder WHERE settlement_date = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_binder_delta_2: %d rows', len(frame))
    return frame


def load_fleet_binder_period(conn, binder_no: str) -> pd.DataFrame:
    """Read the fleet binder rows for one binder no and tidy the column types."""
    query = (
        "SELECT binder_no, fleet_ref, quantity, settlement_date, sum_insured, broker_ref "
        "FROM qnm.fleet_binder WHERE binder_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(binder_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_binder_period: %d rows', len(frame))
    return frame


def is_fleet_binder_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet binder recalculates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_binder_period_2(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet binder rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT binder_no, fleet_ref, quantity, settlement_date, sum_insured, broker_ref "
        "FROM qnm.fleet_binder WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_binder_period_2: %d rows', len(frame))
    return frame


def load_fleet_binder_daily(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the fleet binder rows for one tax amount and tidy the column types."""
    query = (
        "SELECT binder_no, fleet_ref, quantity, settlement_date, sum_insured, broker_ref "
        "FROM qnm.fleet_binder WHERE tax_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_fleet_binder_daily: %d rows', len(frame))
    return frame


