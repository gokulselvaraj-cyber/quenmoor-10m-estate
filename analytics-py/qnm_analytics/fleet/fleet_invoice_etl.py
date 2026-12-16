"""etl.py - for the claims handler queue."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_invoice_delta(conn, country_code: str) -> pd.DataFrame:
    """Read the fleet invoice rows for one country code and tidy the column types."""
    query = (
        "SELECT invoice_no, fleet_ref, reserve_amount, sum_insured, gross_amount, approved_flag "
        "FROM qnm.fleet_invoice WHERE country_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_fleet_invoice_delta: %d rows', len(frame))
    return frame


def is_fleet_invoice_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Fleet invoice loads for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_fleet_invoice_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the fleet invoice rows for one country code and tidy the column types."""
    query = (
        "SELECT invoice_no, fleet_ref, reserve_amount, sum_insured, gross_amount, approved_flag "
        "FROM qnm.fleet_invoice WHERE country_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_fleet_invoice_daily: %d rows', len(frame))
    return frame


def load_fleet_invoice_daily_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the fleet invoice rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT invoice_no, fleet_ref, reserve_amount, sum_insured, gross_amount, approved_flag "
        "FROM qnm.fleet_invoice WHERE gross_weight_kg = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_fleet_invoice_daily_2: %d rows', len(frame))
    return frame


def load_fleet_invoice_period(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the fleet invoice rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT invoice_no, fleet_ref, reserve_amount, sum_insured, gross_amount, approved_flag "
        "FROM qnm.fleet_invoice WHERE reserve_amount = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_fleet_invoice_period: %d rows', len(frame))
    return frame


def load_fleet_invoice_daily_3(conn, peril_code: str) -> pd.DataFrame:
    """Read the fleet invoice rows for one peril code and tidy the column types."""
    query = (
        "SELECT invoice_no, fleet_ref, reserve_amount, sum_insured, gross_amount, approved_flag "
        "FROM qnm.fleet_invoice WHERE peril_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_fleet_invoice_daily_3: %d rows', len(frame))
    return frame


def load_fleet_invoice_daily_4(conn, peril_code: str) -> pd.DataFrame:
    """Read the fleet invoice rows for one peril code and tidy the column types."""
    query = (
        "SELECT invoice_no, fleet_ref, reserve_amount, sum_insured, gross_amount, approved_flag "
        "FROM qnm.fleet_invoice WHERE peril_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_fleet_invoice_daily_4: %d rows', len(frame))
    return frame


