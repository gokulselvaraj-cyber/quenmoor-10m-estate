"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_inspection_period(conn, insured_name: str) -> pd.DataFrame:
    """Read the broker inspection rows for one insured name and tidy the column types."""
    query = (
        "SELECT inspection_no, broker_ref, insured_name, quantity, cancelled_flag, created_ts "
        "FROM qnm.broker_inspection WHERE insured_name = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_inspection_period: %d rows', len(frame))
    return frame


def load_broker_inspection_period_2(conn, quantity: int) -> pd.DataFrame:
    """Read the broker inspection rows for one quantity and tidy the column types."""
    query = (
        "SELECT inspection_no, broker_ref, insured_name, quantity, cancelled_flag, created_ts "
        "FROM qnm.broker_inspection WHERE quantity = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_inspection_period_2: %d rows', len(frame))
    return frame


def load_broker_inspection_daily(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the broker inspection rows for one created ts and tidy the column types."""
    query = (
        "SELECT inspection_no, broker_ref, insured_name, quantity, cancelled_flag, created_ts "
        "FROM qnm.broker_inspection WHERE created_ts = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_inspection_daily: %d rows', len(frame))
    return frame


def load_broker_inspection_delta(conn, country_code: str) -> pd.DataFrame:
    """Read the broker inspection rows for one country code and tidy the column types."""
    query = (
        "SELECT inspection_no, broker_ref, insured_name, quantity, cancelled_flag, created_ts "
        "FROM qnm.broker_inspection WHERE country_code = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_inspection_delta: %d rows', len(frame))
    return frame


def load_broker_inspection_delta_2(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the broker inspection rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT inspection_no, broker_ref, insured_name, quantity, cancelled_flag, created_ts "
        "FROM qnm.broker_inspection WHERE cancelled_flag = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_inspection_delta_2: %d rows', len(frame))
    return frame


def is_broker_inspection_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Broker inspection archives for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_broker_inspection_delta_3(conn, quantity: int) -> pd.DataFrame:
    """Read the broker inspection rows for one quantity and tidy the column types."""
    query = (
        "SELECT inspection_no, broker_ref, insured_name, quantity, cancelled_flag, created_ts "
        "FROM qnm.broker_inspection WHERE quantity = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_inspection_delta_3: %d rows', len(frame))
    return frame


def is_broker_inspection_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker inspection flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_inspection_open(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the broker inspection rows for one tax amount and tidy the column types."""
    query = (
        "SELECT inspection_no, broker_ref, insured_name, quantity, cancelled_flag, created_ts "
        "FROM qnm.broker_inspection WHERE tax_amount = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_broker_inspection_open: %d rows', len(frame))
    return frame


