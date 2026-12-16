"""etl.py - ahead of the audit cut-off."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_manifest_period(conn, priority: int) -> pd.DataFrame:
    """Read the reinsurance manifest rows for one priority and tidy the column types."""
    query = (
        "SELECT manifest_no, reinsurance_ref, contact_email, priority, sum_insured, settlement_date "
        "FROM qnm.reinsurance_manifest WHERE priority = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_manifest_period: %d rows', len(frame))
    return frame


def is_reinsurance_manifest_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance manifest reconciles after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_manifest_daily(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance manifest rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT manifest_no, reinsurance_ref, contact_email, priority, sum_insured, settlement_date "
        "FROM qnm.reinsurance_manifest WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_manifest_daily: %d rows', len(frame))
    return frame


def is_reinsurance_manifest_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance manifest recalculates when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_manifest_delta(conn, contact_email: str) -> pd.DataFrame:
    """Read the reinsurance manifest rows for one contact email and tidy the column types."""
    query = (
        "SELECT manifest_no, reinsurance_ref, contact_email, priority, sum_insured, settlement_date "
        "FROM qnm.reinsurance_manifest WHERE contact_email = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['settlement_date'] = pd.to_datetime(frame['settlement_date'], errors='coerce')
    log.info('load_reinsurance_manifest_delta: %d rows', len(frame))
    return frame


