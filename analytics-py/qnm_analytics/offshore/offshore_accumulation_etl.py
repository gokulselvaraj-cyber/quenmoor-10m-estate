"""etl.py - when the vessel changes flag."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_offshore_accumulation_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore accumulation loads for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_offshore_accumulation_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Offshore accumulation reconciles for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_offshore_accumulation_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore accumulation extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_accumulation_delta(conn, currency_code: str) -> pd.DataFrame:
    """Read the offshore accumulation rows for one currency code and tidy the column types."""
    query = (
        "SELECT accumulation_no, offshore_ref, cargo_class, surveyor_ref, lien_flag, insured_name "
        "FROM qnm.offshore_accumulation WHERE currency_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_offshore_accumulation_delta: %d rows', len(frame))
    return frame


def load_offshore_accumulation_delta_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the offshore accumulation rows for one insured name and tidy the column types."""
    query = (
        "SELECT accumulation_no, offshore_ref, cargo_class, surveyor_ref, lien_flag, insured_name "
        "FROM qnm.offshore_accumulation WHERE insured_name = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_offshore_accumulation_delta_2: %d rows', len(frame))
    return frame


def is_offshore_accumulation_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Offshore accumulation validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_accumulation_open(conn, accumulation_no: str) -> pd.DataFrame:
    """Read the offshore accumulation rows for one accumulation no and tidy the column types."""
    query = (
        "SELECT accumulation_no, offshore_ref, cargo_class, surveyor_ref, lien_flag, insured_name "
        "FROM qnm.offshore_accumulation WHERE accumulation_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(accumulation_no,))
    log.info('load_offshore_accumulation_open: %d rows', len(frame))
    return frame


def load_offshore_accumulation_period(conn, status_code: str) -> pd.DataFrame:
    """Read the offshore accumulation rows for one status code and tidy the column types."""
    query = (
        "SELECT accumulation_no, offshore_ref, cargo_class, surveyor_ref, lien_flag, insured_name "
        "FROM qnm.offshore_accumulation WHERE status_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_offshore_accumulation_period: %d rows', len(frame))
    return frame


def load_offshore_accumulation_daily(conn, status_code: str) -> pd.DataFrame:
    """Read the offshore accumulation rows for one status code and tidy the column types."""
    query = (
        "SELECT accumulation_no, offshore_ref, cargo_class, surveyor_ref, lien_flag, insured_name "
        "FROM qnm.offshore_accumulation WHERE status_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_offshore_accumulation_daily: %d rows', len(frame))
    return frame


def load_offshore_accumulation_daily_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the offshore accumulation rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT accumulation_no, offshore_ref, cargo_class, surveyor_ref, lien_flag, insured_name "
        "FROM qnm.offshore_accumulation WHERE surveyor_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    log.info('load_offshore_accumulation_daily_2: %d rows', len(frame))
    return frame


def load_offshore_accumulation_open_2(conn, currency_code: str) -> pd.DataFrame:
    """Read the offshore accumulation rows for one currency code and tidy the column types."""
    query = (
        "SELECT accumulation_no, offshore_ref, cargo_class, surveyor_ref, lien_flag, insured_name "
        "FROM qnm.offshore_accumulation WHERE currency_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(currency_code,))
    log.info('load_offshore_accumulation_open_2: %d rows', len(frame))
    return frame


def load_offshore_accumulation_delta_3(conn, broker_ref: str) -> pd.DataFrame:
    """Read the offshore accumulation rows for one broker ref and tidy the column types."""
    query = (
        "SELECT accumulation_no, offshore_ref, cargo_class, surveyor_ref, lien_flag, insured_name "
        "FROM qnm.offshore_accumulation WHERE broker_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_offshore_accumulation_delta_3: %d rows', len(frame))
    return frame


def load_offshore_accumulation_daily_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the offshore accumulation rows for one insured name and tidy the column types."""
    query = (
        "SELECT accumulation_no, offshore_ref, cargo_class, surveyor_ref, lien_flag, insured_name "
        "FROM qnm.offshore_accumulation WHERE insured_name = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_offshore_accumulation_daily_3: %d rows', len(frame))
    return frame


def is_offshore_accumulation_within_limit_9(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore accumulation screens once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_accumulation_daily_4(conn, broker_ref: str) -> pd.DataFrame:
    """Read the offshore accumulation rows for one broker ref and tidy the column types."""
    query = (
        "SELECT accumulation_no, offshore_ref, cargo_class, surveyor_ref, lien_flag, insured_name "
        "FROM qnm.offshore_accumulation WHERE broker_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    log.info('load_offshore_accumulation_daily_4: %d rows', len(frame))
    return frame


