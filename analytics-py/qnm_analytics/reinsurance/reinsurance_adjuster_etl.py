"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_reinsurance_adjuster_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance adjuster loads when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_adjuster_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance adjuster extracts for the claims handler queue."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_adjuster_period(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance adjuster rows for one tax amount and tidy the column types."""
    query = (
        "SELECT adjuster_no, reinsurance_ref, created_by, broker_ref, line_count, tax_amount "
        "FROM qnm.reinsurance_adjuster WHERE tax_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_adjuster_period: %d rows', len(frame))
    return frame


def load_reinsurance_adjuster_daily(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance adjuster rows for one tax amount and tidy the column types."""
    query = (
        "SELECT adjuster_no, reinsurance_ref, created_by, broker_ref, line_count, tax_amount "
        "FROM qnm.reinsurance_adjuster WHERE tax_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_adjuster_daily: %d rows', len(frame))
    return frame


def load_reinsurance_adjuster_daily_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the reinsurance adjuster rows for one broker ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, reinsurance_ref, created_by, broker_ref, line_count, tax_amount "
        "FROM qnm.reinsurance_adjuster WHERE broker_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_adjuster_daily_2: %d rows', len(frame))
    return frame


def is_reinsurance_adjuster_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance adjuster validates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_adjuster_daily_3(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance adjuster rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, reinsurance_ref, created_by, broker_ref, line_count, tax_amount "
        "FROM qnm.reinsurance_adjuster WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_adjuster_daily_3: %d rows', len(frame))
    return frame


def load_reinsurance_adjuster_daily_4(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance adjuster rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, reinsurance_ref, created_by, broker_ref, line_count, tax_amount "
        "FROM qnm.reinsurance_adjuster WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_adjuster_daily_4: %d rows', len(frame))
    return frame


def load_reinsurance_adjuster_open(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance adjuster rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT adjuster_no, reinsurance_ref, created_by, broker_ref, line_count, tax_amount "
        "FROM qnm.reinsurance_adjuster WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_adjuster_open: %d rows', len(frame))
    return frame


def load_reinsurance_adjuster_daily_5(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the reinsurance adjuster rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT adjuster_no, reinsurance_ref, created_by, broker_ref, line_count, tax_amount "
        "FROM qnm.reinsurance_adjuster WHERE gross_weight_kg = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_adjuster_daily_5: %d rows', len(frame))
    return frame


def is_reinsurance_adjuster_within_appetite_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance adjuster reconciles ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_adjuster_period_2(conn, adjuster_no: str) -> pd.DataFrame:
    """Read the reinsurance adjuster rows for one adjuster no and tidy the column types."""
    query = (
        "SELECT adjuster_no, reinsurance_ref, created_by, broker_ref, line_count, tax_amount "
        "FROM qnm.reinsurance_adjuster WHERE adjuster_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(adjuster_no,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_adjuster_period_2: %d rows', len(frame))
    return frame


def is_reinsurance_adjuster_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance adjuster reverses for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


