"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_reinsurance_binder_daily(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance binder rows for one gross amount and tidy the column types."""
    query = (
        "SELECT binder_no, reinsurance_ref, gross_amount, broker_ref, quantity, net_amount "
        "FROM qnm.reinsurance_binder WHERE gross_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_binder_daily: %d rows', len(frame))
    return frame


def load_reinsurance_binder_delta(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance binder rows for one net amount and tidy the column types."""
    query = (
        "SELECT binder_no, reinsurance_ref, gross_amount, broker_ref, quantity, net_amount "
        "FROM qnm.reinsurance_binder WHERE net_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_binder_delta: %d rows', len(frame))
    return frame


def is_reinsurance_binder_within_limit_2(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Reinsurance binder posts for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_reinsurance_binder_open(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the reinsurance binder rows for one tax amount and tidy the column types."""
    query = (
        "SELECT binder_no, reinsurance_ref, gross_amount, broker_ref, quantity, net_amount "
        "FROM qnm.reinsurance_binder WHERE tax_amount = %s ORDER BY reinsurance_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['gross_amount'] = frame['gross_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_reinsurance_binder_open: %d rows', len(frame))
    return frame


