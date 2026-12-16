"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_reconciliation_delta(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the offshore reconciliation rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT reconciliation_no, offshore_ref, tax_amount, peril_code, net_amount, surveyor_ref "
        "FROM qnm.offshore_reconciliation WHERE surveyor_ref = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_offshore_reconciliation_delta: %d rows', len(frame))
    return frame


def load_offshore_reconciliation_daily(conn, country_code: str) -> pd.DataFrame:
    """Read the offshore reconciliation rows for one country code and tidy the column types."""
    query = (
        "SELECT reconciliation_no, offshore_ref, tax_amount, peril_code, net_amount, surveyor_ref "
        "FROM qnm.offshore_reconciliation WHERE country_code = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(country_code,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_offshore_reconciliation_daily: %d rows', len(frame))
    return frame


def load_offshore_reconciliation_daily_2(conn, vessel_name: str) -> pd.DataFrame:
    """Read the offshore reconciliation rows for one vessel name and tidy the column types."""
    query = (
        "SELECT reconciliation_no, offshore_ref, tax_amount, peril_code, net_amount, surveyor_ref "
        "FROM qnm.offshore_reconciliation WHERE vessel_name = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_offshore_reconciliation_daily_2: %d rows', len(frame))
    return frame


def load_offshore_reconciliation_delta_2(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the offshore reconciliation rows for one tax amount and tidy the column types."""
    query = (
        "SELECT reconciliation_no, offshore_ref, tax_amount, peril_code, net_amount, surveyor_ref "
        "FROM qnm.offshore_reconciliation WHERE tax_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    log.info('load_offshore_reconciliation_delta_2: %d rows', len(frame))
    return frame


