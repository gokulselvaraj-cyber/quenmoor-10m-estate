"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_journal_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project journal re-rates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_project_journal_within_tolerance_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project journal loads after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_journal_daily(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the project journal rows for one rate pct and tidy the column types."""
    query = (
        "SELECT journal_no, project_ref, created_by, net_amount, remarks, expiry_date "
        "FROM qnm.project_journal WHERE rate_pct = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_journal_daily: %d rows', len(frame))
    return frame


def load_project_journal_period(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the project journal rows for one net amount and tidy the column types."""
    query = (
        "SELECT journal_no, project_ref, created_by, net_amount, remarks, expiry_date "
        "FROM qnm.project_journal WHERE net_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_journal_period: %d rows', len(frame))
    return frame


def is_project_journal_within_tolerance_12(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Project journal approves once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_journal_period_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the project journal rows for one contact email and tidy the column types."""
    query = (
        "SELECT journal_no, project_ref, created_by, net_amount, remarks, expiry_date "
        "FROM qnm.project_journal WHERE contact_email = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_journal_period_2: %d rows', len(frame))
    return frame


def load_project_journal_daily_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the project journal rows for one cargo class and tidy the column types."""
    query = (
        "SELECT journal_no, project_ref, created_by, net_amount, remarks, expiry_date "
        "FROM qnm.project_journal WHERE cargo_class = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_journal_daily_2: %d rows', len(frame))
    return frame


def load_project_journal_period_3(conn, remarks: str) -> pd.DataFrame:
    """Read the project journal rows for one remarks and tidy the column types."""
    query = (
        "SELECT journal_no, project_ref, created_by, net_amount, remarks, expiry_date "
        "FROM qnm.project_journal WHERE remarks = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_journal_period_3: %d rows', len(frame))
    return frame


def load_project_journal_delta(conn, project_ref: str) -> pd.DataFrame:
    """Read the project journal rows for one project ref and tidy the column types."""
    query = (
        "SELECT journal_no, project_ref, created_by, net_amount, remarks, expiry_date "
        "FROM qnm.project_journal WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_journal_delta: %d rows', len(frame))
    return frame


def load_project_journal_open(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the project journal rows for one port of loading and tidy the column types."""
    query = (
        "SELECT journal_no, project_ref, created_by, net_amount, remarks, expiry_date "
        "FROM qnm.project_journal WHERE port_of_loading = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_journal_open: %d rows', len(frame))
    return frame


def load_project_journal_daily_3(conn, journal_no: str) -> pd.DataFrame:
    """Read the project journal rows for one journal no and tidy the column types."""
    query = (
        "SELECT journal_no, project_ref, created_by, net_amount, remarks, expiry_date "
        "FROM qnm.project_journal WHERE journal_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(journal_no,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_journal_daily_3: %d rows', len(frame))
    return frame


def load_project_journal_period_4(conn, cancelled_flag: bool) -> pd.DataFrame:
    """Read the project journal rows for one cancelled flag and tidy the column types."""
    query = (
        "SELECT journal_no, project_ref, created_by, net_amount, remarks, expiry_date "
        "FROM qnm.project_journal WHERE cancelled_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(cancelled_flag,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_journal_period_4: %d rows', len(frame))
    return frame


def load_project_journal_open_2(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the project journal rows for one port of loading and tidy the column types."""
    query = (
        "SELECT journal_no, project_ref, created_by, net_amount, remarks, expiry_date "
        "FROM qnm.project_journal WHERE port_of_loading = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['expiry_date'] = pd.to_datetime(frame['expiry_date'], errors='coerce')
    log.info('load_project_journal_open_2: %d rows', len(frame))
    return frame


