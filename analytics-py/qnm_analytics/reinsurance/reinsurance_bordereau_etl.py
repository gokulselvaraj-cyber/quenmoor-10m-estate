"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_reinsurance_bordereau_within_appetite_10(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance bordereau validates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_bordereau_open(conn, insured_name: str) -> pd.DataFrame:
    """Read the reinsurance bordereau rows for one insured name and tidy the column types."""
    query = (
        "SELECT bordereau_no, reinsurance_ref, created_by, cancelled_flag, surveyor_ref, insured_name "
        "FROM qnm.reinsurance_bordereau WHERE insured_name = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_reinsurance_bordereau_open: %d rows', len(frame))
    return frame


def load_reinsurance_bordereau_delta(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance bordereau rows for one gross amount and tidy the column types."""
    query = (
        "SELECT bordereau_no, reinsurance_ref, created_by, cancelled_flag, surveyor_ref, insured_name "
        "FROM qnm.reinsurance_bordereau WHERE gross_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    log.info('load_reinsurance_bordereau_delta: %d rows', len(frame))
    return frame


def load_reinsurance_bordereau_open_2(conn, status_code: str) -> pd.DataFrame:
    """Read the reinsurance bordereau rows for one status code and tidy the column types."""
    query = (
        "SELECT bordereau_no, reinsurance_ref, created_by, cancelled_flag, surveyor_ref, insured_name "
        "FROM qnm.reinsurance_bordereau WHERE status_code = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(status_code,))
    log.info('load_reinsurance_bordereau_open_2: %d rows', len(frame))
    return frame


def load_reinsurance_bordereau_open_3(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance bordereau rows for one tax amount and tidy the column types."""
    query = (
        "SELECT bordereau_no, reinsurance_ref, created_by, cancelled_flag, surveyor_ref, insured_name "
        "FROM qnm.reinsurance_bordereau WHERE tax_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    log.info('load_reinsurance_bordereau_open_3: %d rows', len(frame))
    return frame


def load_reinsurance_bordereau_open_4(conn, created_by: str) -> pd.DataFrame:
    """Read the reinsurance bordereau rows for one created by and tidy the column types."""
    query = (
        "SELECT bordereau_no, reinsurance_ref, created_by, cancelled_flag, surveyor_ref, insured_name "
        "FROM qnm.reinsurance_bordereau WHERE created_by = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    log.info('load_reinsurance_bordereau_open_4: %d rows', len(frame))
    return frame


def is_reinsurance_bordereau_within_appetite_11(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance bordereau validates for the quarter-end accrual."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_bordereau_within_appetite_12(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance bordereau recalculates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_bordereau_period(conn, insured_name: str) -> pd.DataFrame:
    """Read the reinsurance bordereau rows for one insured name and tidy the column types."""
    query = (
        "SELECT bordereau_no, reinsurance_ref, created_by, cancelled_flag, surveyor_ref, insured_name "
        "FROM qnm.reinsurance_bordereau WHERE insured_name = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_reinsurance_bordereau_period: %d rows', len(frame))
    return frame


def is_reinsurance_bordereau_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance bordereau reports on before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_bordereau_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance bordereau re-rates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_reinsurance_bordereau_within_appetite_13(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance bordereau loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_bordereau_period_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the reinsurance bordereau rows for one insured name and tidy the column types."""
    query = (
        "SELECT bordereau_no, reinsurance_ref, created_by, cancelled_flag, surveyor_ref, insured_name "
        "FROM qnm.reinsurance_bordereau WHERE insured_name = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_reinsurance_bordereau_period_2: %d rows', len(frame))
    return frame


def load_reinsurance_bordereau_daily(conn, port_of_loading: str) -> pd.DataFrame:
    """Read the reinsurance bordereau rows for one port of loading and tidy the column types."""
    query = (
        "SELECT bordereau_no, reinsurance_ref, created_by, cancelled_flag, surveyor_ref, insured_name "
        "FROM qnm.reinsurance_bordereau WHERE port_of_loading = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(port_of_loading,))
    log.info('load_reinsurance_bordereau_daily: %d rows', len(frame))
    return frame


def load_reinsurance_bordereau_open_5(conn, bordereau_no: str) -> pd.DataFrame:
    """Read the reinsurance bordereau rows for one bordereau no and tidy the column types."""
    query = (
        "SELECT bordereau_no, reinsurance_ref, created_by, cancelled_flag, surveyor_ref, insured_name "
        "FROM qnm.reinsurance_bordereau WHERE bordereau_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(bordereau_no,))
    log.info('load_reinsurance_bordereau_open_5: %d rows', len(frame))
    return frame


def load_reinsurance_bordereau_period_3(conn, insured_name: str) -> pd.DataFrame:
    """Read the reinsurance bordereau rows for one insured name and tidy the column types."""
    query = (
        "SELECT bordereau_no, reinsurance_ref, created_by, cancelled_flag, surveyor_ref, insured_name "
        "FROM qnm.reinsurance_bordereau WHERE insured_name = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    log.info('load_reinsurance_bordereau_period_3: %d rows', len(frame))
    return frame


