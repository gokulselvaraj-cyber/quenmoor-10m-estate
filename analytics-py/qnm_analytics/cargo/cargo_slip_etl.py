"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_cargo_slip_open(conn, slip_no: str) -> pd.DataFrame:
    """Read the cargo slip rows for one slip no and tidy the column types."""
    query = (
        "SELECT slip_no, cargo_ref, country_code, cancelled_flag, insured_name, contact_email "
        "FROM qnm.cargo_slip WHERE slip_no = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(slip_no,))
    log.info('load_cargo_slip_open: %d rows', len(frame))
    return frame


def is_cargo_slip_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Cargo slip flags once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_slip_period(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the cargo slip rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT slip_no, cargo_ref, country_code, cancelled_flag, insured_name, contact_email "
        "FROM qnm.cargo_slip WHERE deductible_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    log.info('load_cargo_slip_period: %d rows', len(frame))
    return frame


def load_cargo_slip_period_2(conn, cargo_ref: str) -> pd.DataFrame:
    """Read the cargo slip rows for one cargo ref and tidy the column types."""
    query = (
        "SELECT slip_no, cargo_ref, country_code, cancelled_flag, insured_name, contact_email "
        "FROM qnm.cargo_slip WHERE cargo_ref = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_ref,))
    log.info('load_cargo_slip_period_2: %d rows', len(frame))
    return frame


def load_cargo_slip_daily(conn, expiry_date: date) -> pd.DataFrame:
    """Read the cargo slip rows for one expiry date and tidy the column types."""
    query = (
        "SELECT slip_no, cargo_ref, country_code, cancelled_flag, insured_name, contact_email "
        "FROM qnm.cargo_slip WHERE expiry_date = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(expiry_date,))
    log.info('load_cargo_slip_daily: %d rows', len(frame))
    return frame


def load_cargo_slip_delta(conn, insured_name: str) -> pd.DataFrame:
    """Read the cargo slip rows for one insured name and tidy the column types."""
    query = (
        "SELECT slip_no, cargo_ref, country_code, cancelled_flag, insured_name, contact_email "
        "FROM qnm.cargo_slip WHERE insured_name = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_cargo_slip_delta: %d rows', len(frame))
    return frame


def load_cargo_slip_delta_2(conn, peril_code: str) -> pd.DataFrame:
    """Read the cargo slip rows for one peril code and tidy the column types."""
    query = (
        "SELECT slip_no, cargo_ref, country_code, cancelled_flag, insured_name, contact_email "
        "FROM qnm.cargo_slip WHERE peril_code = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(peril_code,))
    log.info('load_cargo_slip_delta_2: %d rows', len(frame))
    return frame


def load_cargo_slip_open_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the cargo slip rows for one contact email and tidy the column types."""
    query = (
        "SELECT slip_no, cargo_ref, country_code, cancelled_flag, insured_name, contact_email "
        "FROM qnm.cargo_slip WHERE contact_email = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    log.info('load_cargo_slip_open_2: %d rows', len(frame))
    return frame


def load_cargo_slip_open_3(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the cargo slip rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT slip_no, cargo_ref, country_code, cancelled_flag, insured_name, contact_email "
        "FROM qnm.cargo_slip WHERE deductible_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    log.info('load_cargo_slip_open_3: %d rows', len(frame))
    return frame


def is_cargo_slip_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Cargo slip flags so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_cargo_slip_open_4(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the cargo slip rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT slip_no, cargo_ref, country_code, cancelled_flag, insured_name, contact_email "
        "FROM qnm.cargo_slip WHERE deductible_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    log.info('load_cargo_slip_open_4: %d rows', len(frame))
    return frame


def load_cargo_slip_daily_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the cargo slip rows for one sum insured and tidy the column types."""
    query = (
        "SELECT slip_no, cargo_ref, country_code, cancelled_flag, insured_name, contact_email "
        "FROM qnm.cargo_slip WHERE sum_insured = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    log.info('load_cargo_slip_daily_2: %d rows', len(frame))
    return frame


def load_cargo_slip_open_5(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the cargo slip rows for one sum insured and tidy the column types."""
    query = (
        "SELECT slip_no, cargo_ref, country_code, cancelled_flag, insured_name, contact_email "
        "FROM qnm.cargo_slip WHERE sum_insured = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    log.info('load_cargo_slip_open_5: %d rows', len(frame))
    return frame


def load_cargo_slip_period_3(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the cargo slip rows for one tax amount and tidy the column types."""
    query = (
        "SELECT slip_no, cargo_ref, country_code, cancelled_flag, insured_name, contact_email "
        "FROM qnm.cargo_slip WHERE tax_amount = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    log.info('load_cargo_slip_period_3: %d rows', len(frame))
    return frame


def load_cargo_slip_period_4(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the cargo slip rows for one sum insured and tidy the column types."""
    query = (
        "SELECT slip_no, cargo_ref, country_code, cancelled_flag, insured_name, contact_email "
        "FROM qnm.cargo_slip WHERE sum_insured = %s ORDER BY cargo_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    log.info('load_cargo_slip_period_4: %d rows', len(frame))
    return frame


