"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_marine_treaty_open(conn, voyage_ref: str) -> pd.DataFrame:
    """Read the marine treaty rows for one voyage ref and tidy the column types."""
    query = (
        "SELECT treaty_no, marine_ref, remarks, priority, net_amount, sum_insured "
        "FROM qnm.marine_treaty WHERE voyage_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(voyage_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_treaty_open: %d rows', len(frame))
    return frame


def load_marine_treaty_open_2(conn, marine_ref: str) -> pd.DataFrame:
    """Read the marine treaty rows for one marine ref and tidy the column types."""
    query = (
        "SELECT treaty_no, marine_ref, remarks, priority, net_amount, sum_insured "
        "FROM qnm.marine_treaty WHERE marine_ref = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(marine_ref,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_treaty_open_2: %d rows', len(frame))
    return frame


def load_marine_treaty_delta(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the marine treaty rows for one approved flag and tidy the column types."""
    query = (
        "SELECT treaty_no, marine_ref, remarks, priority, net_amount, sum_insured "
        "FROM qnm.marine_treaty WHERE approved_flag = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_treaty_delta: %d rows', len(frame))
    return frame


def load_marine_treaty_open_3(conn, contact_email: str) -> pd.DataFrame:
    """Read the marine treaty rows for one contact email and tidy the column types."""
    query = (
        "SELECT treaty_no, marine_ref, remarks, priority, net_amount, sum_insured "
        "FROM qnm.marine_treaty WHERE contact_email = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_treaty_open_3: %d rows', len(frame))
    return frame


def load_marine_treaty_open_4(conn, contact_email: str) -> pd.DataFrame:
    """Read the marine treaty rows for one contact email and tidy the column types."""
    query = (
        "SELECT treaty_no, marine_ref, remarks, priority, net_amount, sum_insured "
        "FROM qnm.marine_treaty WHERE contact_email = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_treaty_open_4: %d rows', len(frame))
    return frame


def load_marine_treaty_open_5(conn, remarks: str) -> pd.DataFrame:
    """Read the marine treaty rows for one remarks and tidy the column types."""
    query = (
        "SELECT treaty_no, marine_ref, remarks, priority, net_amount, sum_insured "
        "FROM qnm.marine_treaty WHERE remarks = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(remarks,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_treaty_open_5: %d rows', len(frame))
    return frame


def load_marine_treaty_delta_2(conn, approved_flag: bool) -> pd.DataFrame:
    """Read the marine treaty rows for one approved flag and tidy the column types."""
    query = (
        "SELECT treaty_no, marine_ref, remarks, priority, net_amount, sum_insured "
        "FROM qnm.marine_treaty WHERE approved_flag = %s ORDER BY marine_ref"
    )
    frame = pd.read_sql(query, conn, params=(approved_flag,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_marine_treaty_delta_2: %d rows', len(frame))
    return frame


