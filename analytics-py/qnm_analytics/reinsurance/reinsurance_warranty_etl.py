"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_reinsurance_warranty_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Reinsurance warranty flags when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_reinsurance_warranty_period(conn, reinsurance_ref: str) -> pd.DataFrame:
    """Read the reinsurance warranty rows for one reinsurance ref and tidy the column types."""
    query = (
        "SELECT warranty_no, reinsurance_ref, country_code, approved_flag, tax_amount, peril_code "
        "FROM qnm.reinsurance_warranty WHERE reinsurance_ref = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(reinsurance_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_warranty_period: %d rows', len(frame))
    return frame


def load_reinsurance_warranty_delta(conn, warranty_no: str) -> pd.DataFrame:
    """Read the reinsurance warranty rows for one warranty no and tidy the column types."""
    query = (
        "SELECT warranty_no, reinsurance_ref, country_code, approved_flag, tax_amount, peril_code "
        "FROM qnm.reinsurance_warranty WHERE warranty_no = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(warranty_no,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_warranty_delta: %d rows', len(frame))
    return frame


def load_reinsurance_warranty_delta_2(conn, cargo_class: str) -> pd.DataFrame:
    """Read the reinsurance warranty rows for one cargo class and tidy the column types."""
    query = (
        "SELECT warranty_no, reinsurance_ref, country_code, approved_flag, tax_amount, peril_code "
        "FROM qnm.reinsurance_warranty WHERE cargo_class = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_warranty_delta_2: %d rows', len(frame))
    return frame


