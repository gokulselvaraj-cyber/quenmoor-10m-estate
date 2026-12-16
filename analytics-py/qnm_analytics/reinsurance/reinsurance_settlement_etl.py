"""etl.py - for the quarter-end accrual."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_settlement_delta(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance settlement rows for one tax amount and tidy the column types."""
    query = (
        "SELECT settlement_no, reinsurance_ref, contact_email, broker_ref, tax_amount, vessel_name "
        "FROM qnm.reinsurance_settlement WHERE tax_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_settlement_delta: %d rows', len(frame))
    return frame


def is_reinsurance_settlement_within_tolerance_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Reinsurance settlement screens when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_settlement_open(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance settlement rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT settlement_no, reinsurance_ref, contact_email, broker_ref, tax_amount, vessel_name "
        "FROM qnm.reinsurance_settlement WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_settlement_open: %d rows', len(frame))
    return frame


def load_reinsurance_settlement_open_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the reinsurance settlement rows for one broker ref and tidy the column types."""
    query = (
        "SELECT settlement_no, reinsurance_ref, contact_email, broker_ref, tax_amount, vessel_name "
        "FROM qnm.reinsurance_settlement WHERE broker_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_settlement_open_2: %d rows', len(frame))
    return frame


