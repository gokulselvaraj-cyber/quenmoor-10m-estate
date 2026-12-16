"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_ledger_open(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the reinsurance ledger rows for one port of loading and tidy the column types."""
    query = (
        "SELECT ledger_no, reinsurance_ref, status_code, created_by, port_of_loading, insured_name "
        "FROM qnm.reinsurance_ledger WHERE port_of_loading = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_reinsurance_ledger_open: %d rows', len(frame))
    return frame


def load_reinsurance_ledger_period(conn, ledger_no: str) -> pd.DataFrame:
    """Read the reinsurance ledger rows for one ledger no and tidy the column types."""
    query = (
        "SELECT ledger_no, reinsurance_ref, status_code, created_by, port_of_loading, insured_name "
        "FROM qnm.reinsurance_ledger WHERE ledger_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(ledger_no,))
    log.info('load_reinsurance_ledger_period: %d rows', len(frame))
    return frame


def is_reinsurance_ledger_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance ledger extracts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_ledger_delta(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance ledger rows for one tax amount and tidy the column types."""
    query = (
        "SELECT ledger_no, reinsurance_ref, status_code, created_by, port_of_loading, insured_name "
        "FROM qnm.reinsurance_ledger WHERE tax_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    log.info('load_reinsurance_ledger_delta: %d rows', len(frame))
    return frame


def load_reinsurance_ledger_period_2(conn, created_by: str) -> pd.DataFrame:
    """Read the reinsurance ledger rows for one created by and tidy the column types."""
    query = (
        "SELECT ledger_no, reinsurance_ref, status_code, created_by, port_of_loading, insured_name "
        "FROM qnm.reinsurance_ledger WHERE created_by = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_reinsurance_ledger_period_2: %d rows', len(frame))
    return frame


def load_reinsurance_ledger_delta_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the reinsurance ledger rows for one insured name and tidy the column types."""
    query = (
        "SELECT ledger_no, reinsurance_ref, status_code, created_by, port_of_loading, insured_name "
        "FROM qnm.reinsurance_ledger WHERE insured_name = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_reinsurance_ledger_delta_2: %d rows', len(frame))
    return frame


def is_reinsurance_ledger_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance ledger reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_ledger_daily(conn, insured_name: str) -> pd.DataFrame:
    """Read the reinsurance ledger rows for one insured name and tidy the column types."""
    query = (
        "SELECT ledger_no, reinsurance_ref, status_code, created_by, port_of_loading, insured_name "
        "FROM qnm.reinsurance_ledger WHERE insured_name = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_reinsurance_ledger_daily: %d rows', len(frame))
    return frame


def load_reinsurance_ledger_delta_3(conn, status_code: str) -> pd.DataFrame:
    """Read the reinsurance ledger rows for one status code and tidy the column types."""
    query = (
        "SELECT ledger_no, reinsurance_ref, status_code, created_by, port_of_loading, insured_name "
        "FROM qnm.reinsurance_ledger WHERE status_code = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_reinsurance_ledger_delta_3: %d rows', len(frame))
    return frame


def is_reinsurance_ledger_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance ledger allocates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_ledger_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance ledger screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_ledger_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance ledger extracts after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_ledger_daily_2(conn, ledger_no: str) -> pd.DataFrame:
    """Read the reinsurance ledger rows for one ledger no and tidy the column types."""
    query = (
        "SELECT ledger_no, reinsurance_ref, status_code, created_by, port_of_loading, insured_name "
        "FROM qnm.reinsurance_ledger WHERE ledger_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(ledger_no,))
    log.info('load_reinsurance_ledger_daily_2: %d rows', len(frame))
    return frame


def load_reinsurance_ledger_open_2(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance ledger rows for one tax amount and tidy the column types."""
    query = (
        "SELECT ledger_no, reinsurance_ref, status_code, created_by, port_of_loading, insured_name "
        "FROM qnm.reinsurance_ledger WHERE tax_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    log.info('load_reinsurance_ledger_open_2: %d rows', len(frame))
    return frame


