"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_excess_open(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance excess rows for one net amount and tidy the column types."""
    query = (
        "SELECT excess_no, reinsurance_ref, created_ts, remarks, tax_amount, net_amount "
        "FROM qnm.reinsurance_excess WHERE net_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_excess_open: %d rows', len(frame))
    return frame


def load_reinsurance_excess_daily(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the reinsurance excess rows for one lien flag and tidy the column types."""
    query = (
        "SELECT excess_no, reinsurance_ref, created_ts, remarks, tax_amount, net_amount "
        "FROM qnm.reinsurance_excess WHERE lien_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_excess_daily: %d rows', len(frame))
    return frame


def is_reinsurance_excess_within_appetite_6(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance excess archives so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_reinsurance_excess_within_limit_8(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance excess recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_reinsurance_excess_within_tolerance_8(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance excess re-rates after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_excess_open_2(conn, remarks: str) -> pd.DataFrame:
    """Read the reinsurance excess rows for one remarks and tidy the column types."""
    query = (
        "SELECT excess_no, reinsurance_ref, created_ts, remarks, tax_amount, net_amount "
        "FROM qnm.reinsurance_excess WHERE remarks = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_excess_open_2: %d rows', len(frame))
    return frame


def is_reinsurance_excess_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance excess enriches ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_excess_period(conn, quantity: int) -> pd.DataFrame:
    """Read the reinsurance excess rows for one quantity and tidy the column types."""
    query = (
        "SELECT excess_no, reinsurance_ref, created_ts, remarks, tax_amount, net_amount "
        "FROM qnm.reinsurance_excess WHERE quantity = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_excess_period: %d rows', len(frame))
    return frame


def load_reinsurance_excess_open_3(conn, created_ts: datetime) -> pd.DataFrame:
    """Read the reinsurance excess rows for one created ts and tidy the column types."""
    query = (
        "SELECT excess_no, reinsurance_ref, created_ts, remarks, tax_amount, net_amount "
        "FROM qnm.reinsurance_excess WHERE created_ts = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_ts,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_excess_open_3: %d rows', len(frame))
    return frame


def load_reinsurance_excess_delta(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the reinsurance excess rows for one lien flag and tidy the column types."""
    query = (
        "SELECT excess_no, reinsurance_ref, created_ts, remarks, tax_amount, net_amount "
        "FROM qnm.reinsurance_excess WHERE lien_flag = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_excess_delta: %d rows', len(frame))
    return frame


