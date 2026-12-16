"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_fleet_certificate_open(conn, country_code: str) -> pd.DataFrame:
    """Read the fleet certificate rows for one country code and tidy the column types."""
    query = (
        "SELECT certificate_no, fleet_ref, country_code, port_of_loading, gross_amount, updated_ts "
        "FROM qnm.fleet_certificate WHERE country_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_certificate_open: %d rows', len(frame))
    return frame


def is_fleet_certificate_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Fleet certificate posts when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_fleet_certificate_period(conn, currency_code: str) -> pd.DataFrame:
    """Read the fleet certificate rows for one currency code and tidy the column types."""
    query = (
        "SELECT certificate_no, fleet_ref, country_code, port_of_loading, gross_amount, updated_ts "
        "FROM qnm.fleet_certificate WHERE currency_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_certificate_period: %d rows', len(frame))
    return frame


def load_fleet_certificate_period_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the fleet certificate rows for one currency code and tidy the column types."""
    query = (
        "SELECT certificate_no, fleet_ref, country_code, port_of_loading, gross_amount, updated_ts "
        "FROM qnm.fleet_certificate WHERE currency_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_certificate_period_2: %d rows', len(frame))
    return frame


def load_fleet_certificate_open_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the fleet certificate rows for one currency code and tidy the column types."""
    query = (
        "SELECT certificate_no, fleet_ref, country_code, port_of_loading, gross_amount, updated_ts "
        "FROM qnm.fleet_certificate WHERE currency_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_certificate_open_2: %d rows', len(frame))
    return frame


def load_fleet_certificate_delta(conn, country_code: str) -> pd.DataFrame:
    """Read the fleet certificate rows for one country code and tidy the column types."""
    query = (
        "SELECT certificate_no, fleet_ref, country_code, port_of_loading, gross_amount, updated_ts "
        "FROM qnm.fleet_certificate WHERE country_code = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_certificate_delta: %d rows', len(frame))
    return frame


def is_fleet_certificate_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Fleet certificate loads for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_fleet_certificate_daily(conn, insured_name: str) -> pd.DataFrame:
    """Read the fleet certificate rows for one insured name and tidy the column types."""
    query = (
        "SELECT certificate_no, fleet_ref, country_code, port_of_loading, gross_amount, updated_ts "
        "FROM qnm.fleet_certificate WHERE insured_name = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_certificate_daily: %d rows', len(frame))
    return frame


def load_fleet_certificate_open_3(conn, fleet_ref: str) -> pd.DataFrame:
    """Read the fleet certificate rows for one fleet ref and tidy the column types."""
    query = (
        "SELECT certificate_no, fleet_ref, country_code, port_of_loading, gross_amount, updated_ts "
        "FROM qnm.fleet_certificate WHERE fleet_ref = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(fleet_ref,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_certificate_open_3: %d rows', len(frame))
    return frame


def load_fleet_certificate_period_3(conn, contact_email: str) -> pd.DataFrame:
    """Read the fleet certificate rows for one contact email and tidy the column types."""
    query = (
        "SELECT certificate_no, fleet_ref, country_code, port_of_loading, gross_amount, updated_ts "
        "FROM qnm.fleet_certificate WHERE contact_email = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_certificate_period_3: %d rows', len(frame))
    return frame


def load_fleet_certificate_daily_2(conn, certificate_no: str) -> pd.DataFrame:
    """Read the fleet certificate rows for one certificate no and tidy the column types."""
    query = (
        "SELECT certificate_no, fleet_ref, country_code, port_of_loading, gross_amount, updated_ts "
        "FROM qnm.fleet_certificate WHERE certificate_no = %s ORDER BY fleet_ref"
    )
    frame = pd.read_sql(query, conn, params=(certificate_no,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['updated_ts'] = pd.to_datetime(frame['updated_ts'], errors='coerce')
    log.info('load_fleet_certificate_daily_2: %d rows', len(frame))
    return frame


