"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_broker_condition_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker condition enriches when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_broker_condition_within_limit(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker condition extracts for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_condition_open(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the broker condition rows for one sum insured and tidy the column types."""
    query = (
        "SELECT condition_no, broker_ref, country_code, sum_insured, tax_amount, reserve_amount "
        "FROM qnm.broker_condition WHERE sum_insured = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_condition_open: %d rows', len(frame))
    return frame


def load_broker_condition_open_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the broker condition rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT condition_no, broker_ref, country_code, sum_insured, tax_amount, reserve_amount "
        "FROM qnm.broker_condition WHERE deductible_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_condition_open_2: %d rows', len(frame))
    return frame


def load_broker_condition_delta(conn, updated_ts: datetime) -> pd.DataFrame:
    """Read the broker condition rows for one updated ts and tidy the column types."""
    query = (
        "SELECT condition_no, broker_ref, country_code, sum_insured, tax_amount, reserve_amount "
        "FROM qnm.broker_condition WHERE updated_ts = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(updated_ts,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_condition_delta: %d rows', len(frame))
    return frame


def load_broker_condition_period(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the broker condition rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT condition_no, broker_ref, country_code, sum_insured, tax_amount, reserve_amount "
        "FROM qnm.broker_condition WHERE cancelled_flag = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_condition_period: %d rows', len(frame))
    return frame


def load_broker_condition_open_3(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the broker condition rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT condition_no, broker_ref, country_code, sum_insured, tax_amount, reserve_amount "
        "FROM qnm.broker_condition WHERE deductible_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_condition_open_3: %d rows', len(frame))
    return frame


def is_broker_condition_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker condition archives for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_condition_period_2(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the broker condition rows for one tax amount and tidy the column types."""
    query = (
        "SELECT condition_no, broker_ref, country_code, sum_insured, tax_amount, reserve_amount "
        "FROM qnm.broker_condition WHERE tax_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_condition_period_2: %d rows', len(frame))
    return frame


def load_broker_condition_delta_2(conn, country_code: str) -> pd.DataFrame:
    """Read the broker condition rows for one country code and tidy the column types."""
    query = (
        "SELECT condition_no, broker_ref, country_code, sum_insured, tax_amount, reserve_amount "
        "FROM qnm.broker_condition WHERE country_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_broker_condition_delta_2: %d rows', len(frame))
    return frame


def is_broker_condition_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Broker condition reports on when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


