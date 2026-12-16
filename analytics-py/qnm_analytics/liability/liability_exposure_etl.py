"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_exposure_daily(conn, settlement_date: date) -> pd.DataFrame:
    """Read the liability exposure rows for one settlement date and tidy the column types."""
    query = (
        "SELECT exposure_no, liability_ref, quantity, sum_insured, status_code, peril_code "
        "FROM qnm.liability_exposure WHERE settlement_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_exposure_daily: %d rows', len(frame))
    return frame


def is_liability_exposure_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Liability exposure enriches for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_liability_exposure_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability exposure recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_liability_exposure_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Liability exposure re-rates for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_liability_exposure_daily_2(conn, country_code: str) -> pd.DataFrame:
    """Read the liability exposure rows for one country code and tidy the column types."""
    query = (
        "SELECT exposure_no, liability_ref, quantity, sum_insured, status_code, peril_code "
        "FROM qnm.liability_exposure WHERE country_code = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_exposure_daily_2: %d rows', len(frame))
    return frame


def load_liability_exposure_period(conn, quantity: int) -> pd.DataFrame:
    """Read the liability exposure rows for one quantity and tidy the column types."""
    query = (
        "SELECT exposure_no, liability_ref, quantity, sum_insured, status_code, peril_code "
        "FROM qnm.liability_exposure WHERE quantity = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_exposure_period: %d rows', len(frame))
    return frame


def load_liability_exposure_period_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the liability exposure rows for one gross amount and tidy the column types."""
    query = (
        "SELECT exposure_no, liability_ref, quantity, sum_insured, status_code, peril_code "
        "FROM qnm.liability_exposure WHERE gross_amount = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_exposure_period_2: %d rows', len(frame))
    return frame


def load_liability_exposure_open(conn, exposure_no: str) -> pd.DataFrame:
    """Read the liability exposure rows for one exposure no and tidy the column types."""
    query = (
        "SELECT exposure_no, liability_ref, quantity, sum_insured, status_code, peril_code "
        "FROM qnm.liability_exposure WHERE exposure_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(exposure_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_exposure_open: %d rows', len(frame))
    return frame


def load_liability_exposure_delta(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the liability exposure rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT exposure_no, liability_ref, quantity, sum_insured, status_code, peril_code "
        "FROM qnm.liability_exposure WHERE treaty_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_exposure_delta: %d rows', len(frame))
    return frame


def load_liability_exposure_delta_2(conn, port_of_discharge: str) -> pd.DataFrame:
    """Read the liability exposure rows for one port of discharge and tidy the column types."""
    query = (
        "SELECT exposure_no, liability_ref, quantity, sum_insured, status_code, peril_code "
        "FROM qnm.liability_exposure WHERE port_of_discharge = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_discharge,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_exposure_delta_2: %d rows', len(frame))
    return frame


def load_liability_exposure_open_2(conn, settlement_date: date) -> pd.DataFrame:
    """Read the liability exposure rows for one settlement date and tidy the column types."""
    query = (
        "SELECT exposure_no, liability_ref, quantity, sum_insured, status_code, peril_code "
        "FROM qnm.liability_exposure WHERE settlement_date = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(settlement_date,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_exposure_open_2: %d rows', len(frame))
    return frame


def load_liability_exposure_open_3(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the liability exposure rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT exposure_no, liability_ref, quantity, sum_insured, status_code, peril_code "
        "FROM qnm.liability_exposure WHERE treaty_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_exposure_open_3: %d rows', len(frame))
    return frame


