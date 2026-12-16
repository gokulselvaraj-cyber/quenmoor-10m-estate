"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_commission_delta(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the marine commission rows for one lien flag and tidy the column types."""
    query = (
        "SELECT commission_no, marine_ref, port_of_discharge, status_code, net_amount, remarks "
        "FROM qnm.marine_commission WHERE lien_flag = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_commission_delta: %d rows', len(frame))
    return frame


def load_marine_commission_daily(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the marine commission rows for one sum insured and tidy the column types."""
    query = (
        "SELECT commission_no, marine_ref, port_of_discharge, status_code, net_amount, remarks "
        "FROM qnm.marine_commission WHERE sum_insured = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_commission_daily: %d rows', len(frame))
    return frame


def load_marine_commission_delta_2(conn, commission_no: str) -> pd.DataFrame:
    """Read the marine commission rows for one commission no and tidy the column types."""
    query = (
        "SELECT commission_no, marine_ref, port_of_discharge, status_code, net_amount, remarks "
        "FROM qnm.marine_commission WHERE commission_no = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(commission_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_commission_delta_2: %d rows', len(frame))
    return frame


def load_marine_commission_open(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the marine commission rows for one lien flag and tidy the column types."""
    query = (
        "SELECT commission_no, marine_ref, port_of_discharge, status_code, net_amount, remarks "
        "FROM qnm.marine_commission WHERE lien_flag = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_commission_open: %d rows', len(frame))
    return frame


def load_marine_commission_period(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine commission rows for one marine ref and tidy the column types."""
    query = (
        "SELECT commission_no, marine_ref, port_of_discharge, status_code, net_amount, remarks "
        "FROM qnm.marine_commission WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_commission_period: %d rows', len(frame))
    return frame


def load_marine_commission_delta_3(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the marine commission rows for one sum insured and tidy the column types."""
    query = (
        "SELECT commission_no, marine_ref, port_of_discharge, status_code, net_amount, remarks "
        "FROM qnm.marine_commission WHERE sum_insured = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_commission_delta_3: %d rows', len(frame))
    return frame


def load_marine_commission_open_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the marine commission rows for one contact email and tidy the column types."""
    query = (
        "SELECT commission_no, marine_ref, port_of_discharge, status_code, net_amount, remarks "
        "FROM qnm.marine_commission WHERE contact_email = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_commission_open_2: %d rows', len(frame))
    return frame


def load_marine_commission_daily_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the marine commission rows for one contact email and tidy the column types."""
    query = (
        "SELECT commission_no, marine_ref, port_of_discharge, status_code, net_amount, remarks "
        "FROM qnm.marine_commission WHERE contact_email = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_commission_daily_2: %d rows', len(frame))
    return frame


def load_marine_commission_daily_3(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the marine commission rows for one lien flag and tidy the column types."""
    query = (
        "SELECT commission_no, marine_ref, port_of_discharge, status_code, net_amount, remarks "
        "FROM qnm.marine_commission WHERE lien_flag = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_commission_daily_3: %d rows', len(frame))
    return frame


def load_marine_commission_daily_4(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine commission rows for one marine ref and tidy the column types."""
    query = (
        "SELECT commission_no, marine_ref, port_of_discharge, status_code, net_amount, remarks "
        "FROM qnm.marine_commission WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_marine_commission_daily_4: %d rows', len(frame))
    return frame


def is_marine_commission_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Marine commission reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


