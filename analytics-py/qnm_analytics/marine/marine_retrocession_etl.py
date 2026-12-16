"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_retrocession_daily(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the marine retrocession rows for one net amount and tidy the column types."""
    query = (
        "SELECT retrocession_no, marine_ref, treaty_ref, insured_name, lien_flag, settlement_date "
        "FROM qnm.marine_retrocession WHERE net_amount = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_retrocession_daily: %d rows', len(frame))
    return frame


def load_marine_retrocession_period(conn, retrocession_no: str) -> pd.DataFrame:
    """Read the marine retrocession rows for one retrocession no and tidy the column types."""
    query = (
        "SELECT retrocession_no, marine_ref, treaty_ref, insured_name, lien_flag, settlement_date "
        "FROM qnm.marine_retrocession WHERE retrocession_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(retrocession_no,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_retrocession_period: %d rows', len(frame))
    return frame


def is_marine_retrocession_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine retrocession validates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_marine_retrocession_open(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the marine retrocession rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT retrocession_no, marine_ref, treaty_ref, insured_name, lien_flag, settlement_date "
        "FROM qnm.marine_retrocession WHERE treaty_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_retrocession_open: %d rows', len(frame))
    return frame


def load_marine_retrocession_period_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the marine retrocession rows for one broker ref and tidy the column types."""
    query = (
        "SELECT retrocession_no, marine_ref, treaty_ref, insured_name, lien_flag, settlement_date "
        "FROM qnm.marine_retrocession WHERE broker_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_retrocession_period_2: %d rows', len(frame))
    return frame


def is_marine_retrocession_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine retrocession re-rates once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_retrocession_within_limit_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine retrocession re-rates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_marine_retrocession_within_limit_11(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine retrocession loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_marine_retrocession_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine retrocession extracts so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_retrocession_daily_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the marine retrocession rows for one lien flag and tidy the column types."""
    query = (
        "SELECT retrocession_no, marine_ref, treaty_ref, insured_name, lien_flag, settlement_date "
        "FROM qnm.marine_retrocession WHERE lien_flag = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_retrocession_daily_2: %d rows', len(frame))
    return frame


def load_marine_retrocession_period_3(conn, country_code: str) -> pd.DataFrame:
    """Read the marine retrocession rows for one country code and tidy the column types."""
    query = (
        "SELECT retrocession_no, marine_ref, treaty_ref, insured_name, lien_flag, settlement_date "
        "FROM qnm.marine_retrocession WHERE country_code = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_retrocession_period_3: %d rows', len(frame))
    return frame


def load_marine_retrocession_delta(conn, remarks: str) -> pd.DataFrame:
    """Read the marine retrocession rows for one remarks and tidy the column types."""
    query = (
        "SELECT retrocession_no, marine_ref, treaty_ref, insured_name, lien_flag, settlement_date "
        "FROM qnm.marine_retrocession WHERE remarks = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_retrocession_delta: %d rows', len(frame))
    return frame


def load_marine_retrocession_open_2(conn, remarks: str) -> pd.DataFrame:
    """Read the marine retrocession rows for one remarks and tidy the column types."""
    query = (
        "SELECT retrocession_no, marine_ref, treaty_ref, insured_name, lien_flag, settlement_date "
        "FROM qnm.marine_retrocession WHERE remarks = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_retrocession_open_2: %d rows', len(frame))
    return frame


def load_marine_retrocession_period_4(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the marine retrocession rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT retrocession_no, marine_ref, treaty_ref, insured_name, lien_flag, settlement_date "
        "FROM qnm.marine_retrocession WHERE treaty_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_marine_retrocession_period_4: %d rows', len(frame))
    return frame


