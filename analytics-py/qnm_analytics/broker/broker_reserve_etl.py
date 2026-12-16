"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_broker_reserve_open(conn, treaty_ref: str) -> pd.DataFrame:
    """Read the broker reserve rows for one treaty ref and tidy the column types."""
    query = (
        "SELECT reserve_no, broker_ref, gross_weight_kg, voyage_ref, peril_code, tax_amount "
        "FROM qnm.broker_reserve WHERE treaty_ref = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(treaty_ref,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_broker_reserve_open: %d rows', len(frame))
    return frame


def is_broker_reserve_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker reserve recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_broker_reserve_period(conn, contact_email: str) -> pd.DataFrame:
    """Read the broker reserve rows for one contact email and tidy the column types."""
    query = (
        "SELECT reserve_no, broker_ref, gross_weight_kg, voyage_ref, peril_code, tax_amount "
        "FROM qnm.broker_reserve WHERE contact_email = %s ORDER BY broker_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_broker_reserve_period: %d rows', len(frame))
    return frame


def is_broker_reserve_within_limit_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Broker reserve allocates when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


