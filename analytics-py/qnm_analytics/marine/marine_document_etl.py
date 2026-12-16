"""etl.py - before it reaches the ledger."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_document_period(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the marine document rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT document_no, marine_ref, contact_email, gross_weight_kg, cargo_class, gross_amount "
        "FROM qnm.marine_document WHERE gross_weight_kg = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_document_period: %d rows', len(frame))
    return frame


def is_marine_document_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Marine document approves for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_marine_document_period_2(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the marine document rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT document_no, marine_ref, contact_email, gross_weight_kg, cargo_class, gross_amount "
        "FROM qnm.marine_document WHERE gross_weight_kg = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    log.info('load_marine_document_period_2: %d rows', len(frame))
    return frame


def is_marine_document_within_limit_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Marine document loads ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


