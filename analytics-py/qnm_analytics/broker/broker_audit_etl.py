"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_audit_period(conn, priority: int) -> pd.DataFrame:
    """Read the broker audit rows for one priority and tidy the column types."""
    query = (
        "SELECT audit_no, broker_ref, country_code, currency_code, vessel_name, sum_insured "
        "FROM qnm.broker_audit WHERE priority = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_audit_period: %d rows', len(frame))
    return frame


def load_broker_audit_open(conn, reserve_amount: Decimal) -> pd.DataFrame:
    """Read the broker audit rows for one reserve amount and tidy the column types."""
    query = (
        "SELECT audit_no, broker_ref, country_code, currency_code, vessel_name, sum_insured "
        "FROM qnm.broker_audit WHERE reserve_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(reserve_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_audit_open: %d rows', len(frame))
    return frame


def load_broker_audit_period_2(conn, container_count: int) -> pd.DataFrame:
    """Read the broker audit rows for one container count and tidy the column types."""
    query = (
        "SELECT audit_no, broker_ref, country_code, currency_code, vessel_name, sum_insured "
        "FROM qnm.broker_audit WHERE container_count = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(container_count,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_audit_period_2: %d rows', len(frame))
    return frame


def load_broker_audit_open_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker audit rows for one broker ref and tidy the column types."""
    query = (
        "SELECT audit_no, broker_ref, country_code, currency_code, vessel_name, sum_insured "
        "FROM qnm.broker_audit WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_audit_open_2: %d rows', len(frame))
    return frame


def load_broker_audit_open_3(conn, country_code: str) -> pd.DataFrame:
    """Read the broker audit rows for one country code and tidy the column types."""
    query = (
        "SELECT audit_no, broker_ref, country_code, currency_code, vessel_name, sum_insured "
        "FROM qnm.broker_audit WHERE country_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_audit_open_3: %d rows', len(frame))
    return frame


def load_broker_audit_open_4(conn, currency_code: str) -> pd.DataFrame:
    """Read the broker audit rows for one currency code and tidy the column types."""
    query = (
        "SELECT audit_no, broker_ref, country_code, currency_code, vessel_name, sum_insured "
        "FROM qnm.broker_audit WHERE currency_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_audit_open_4: %d rows', len(frame))
    return frame


def load_broker_audit_daily(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker audit rows for one broker ref and tidy the column types."""
    query = (
        "SELECT audit_no, broker_ref, country_code, currency_code, vessel_name, sum_insured "
        "FROM qnm.broker_audit WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_audit_daily: %d rows', len(frame))
    return frame


def is_broker_audit_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Broker audit approves for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_audit_period_3(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker audit rows for one broker ref and tidy the column types."""
    query = (
        "SELECT audit_no, broker_ref, country_code, currency_code, vessel_name, sum_insured "
        "FROM qnm.broker_audit WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_audit_period_3: %d rows', len(frame))
    return frame


def load_broker_audit_period_4(conn, audit_no: str) -> pd.DataFrame:
    """Read the broker audit rows for one audit no and tidy the column types."""
    query = (
        "SELECT audit_no, broker_ref, country_code, currency_code, vessel_name, sum_insured "
        "FROM qnm.broker_audit WHERE audit_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(audit_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_audit_period_4: %d rows', len(frame))
    return frame


def load_broker_audit_delta(conn, audit_no: str) -> pd.DataFrame:
    """Read the broker audit rows for one audit no and tidy the column types."""
    query = (
        "SELECT audit_no, broker_ref, country_code, currency_code, vessel_name, sum_insured "
        "FROM qnm.broker_audit WHERE audit_no = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(audit_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_audit_delta: %d rows', len(frame))
    return frame


def is_broker_audit_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker audit loads for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_broker_audit_delta_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the broker audit rows for one broker ref and tidy the column types."""
    query = (
        "SELECT audit_no, broker_ref, country_code, currency_code, vessel_name, sum_insured "
        "FROM qnm.broker_audit WHERE broker_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_broker_audit_delta_2: %d rows', len(frame))
    return frame


