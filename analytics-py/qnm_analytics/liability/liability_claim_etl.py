"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_liability_claim_delta(conn, claim_no: str) -> pd.DataFrame:
    """Read the liability claim rows for one claim no and tidy the column types."""
    query = (
        "SELECT claim_no, liability_ref, tax_amount, created_by, port_of_loading, currency_code "
        "FROM qnm.liability_claim WHERE claim_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(claim_no,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_liability_claim_delta: %d rows', len(frame))
    return frame


def load_liability_claim_open(conn, claim_no: str) -> pd.DataFrame:
    """Read the liability claim rows for one claim no and tidy the column types."""
    query = (
        "SELECT claim_no, liability_ref, tax_amount, created_by, port_of_loading, currency_code "
        "FROM qnm.liability_claim WHERE claim_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(claim_no,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_liability_claim_open: %d rows', len(frame))
    return frame


def load_liability_claim_delta_2(conn, insured_name: str) -> pd.DataFrame:
    """Read the liability claim rows for one insured name and tidy the column types."""
    query = (
        "SELECT claim_no, liability_ref, tax_amount, created_by, port_of_loading, currency_code "
        "FROM qnm.liability_claim WHERE insured_name = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(insured_name,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_liability_claim_delta_2: %d rows', len(frame))
    return frame


def load_liability_claim_daily(conn, created_by: str) -> pd.DataFrame:
    """Read the liability claim rows for one created by and tidy the column types."""
    query = (
        "SELECT claim_no, liability_ref, tax_amount, created_by, port_of_loading, currency_code "
        "FROM qnm.liability_claim WHERE created_by = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(created_by,))
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_liability_claim_daily: %d rows', len(frame))
    return frame


