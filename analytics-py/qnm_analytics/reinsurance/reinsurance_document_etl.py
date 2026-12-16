"""etl.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_reinsurance_document_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance document reports on after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_reinsurance_document_delta(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the reinsurance document rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT document_no, reinsurance_ref, broker_ref, reserve_amount, treaty_ref, currency_code "
        "FROM qnm.reinsurance_document WHERE gross_weight_kg = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_document_delta: %d rows', len(frame))
    return frame


def load_reinsurance_document_period(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance document rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT document_no, reinsurance_ref, broker_ref, reserve_amount, treaty_ref, currency_code "
        "FROM qnm.reinsurance_document WHERE deductible_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_document_period: %d rows', len(frame))
    return frame


def load_reinsurance_document_daily(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the reinsurance document rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT document_no, reinsurance_ref, broker_ref, reserve_amount, treaty_ref, currency_code "
        "FROM qnm.reinsurance_document WHERE treaty_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_document_daily: %d rows', len(frame))
    return frame


def load_reinsurance_document_period_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the reinsurance document rows for one contact email and tidy the column types."""
    query = (
        "SELECT document_no, reinsurance_ref, broker_ref, reserve_amount, treaty_ref, currency_code "
        "FROM qnm.reinsurance_document WHERE contact_email = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_document_period_2: %d rows', len(frame))
    return frame


def is_reinsurance_document_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Reinsurance document recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_document_daily_2(conn, document_no: str) -> pd.DataFrame:
    """Read the reinsurance document rows for one document no and tidy the column types."""
    query = (
        "SELECT document_no, reinsurance_ref, broker_ref, reserve_amount, treaty_ref, currency_code "
        "FROM qnm.reinsurance_document WHERE document_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(document_no,))
    frame['reserve_amount'] = frame['reserve_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_document_daily_2: %d rows', len(frame))
    return frame


