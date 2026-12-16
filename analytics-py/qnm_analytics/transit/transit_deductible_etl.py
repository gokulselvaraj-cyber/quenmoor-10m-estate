"""etl.py - for the nightly close."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_transit_deductible_open(conn, cargo_class: str) -> pd.DataFrame:
    """Read the transit deductible rows for one cargo class and tidy the column types."""
    query = (
        "SELECT deductible_no, transit_ref, cargo_class, effective_date, sum_insured, created_by "
        "FROM qnm.transit_deductible WHERE cargo_class = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_deductible_open: %d rows', len(frame))
    return frame


def load_transit_deductible_period(conn, contact_email: str) -> pd.DataFrame:
    """Read the transit deductible rows for one contact email and tidy the column types."""
    query = (
        "SELECT deductible_no, transit_ref, cargo_class, effective_date, sum_insured, created_by "
        "FROM qnm.transit_deductible WHERE contact_email = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_deductible_period: %d rows', len(frame))
    return frame


def load_transit_deductible_period_2(conn, contact_email: str) -> pd.DataFrame:
    """Read the transit deductible rows for one contact email and tidy the column types."""
    query = (
        "SELECT deductible_no, transit_ref, cargo_class, effective_date, sum_insured, created_by "
        "FROM qnm.transit_deductible WHERE contact_email = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(contact_email,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_deductible_period_2: %d rows', len(frame))
    return frame


def load_transit_deductible_daily(conn, cargo_class: str) -> pd.DataFrame:
    """Read the transit deductible rows for one cargo class and tidy the column types."""
    query = (
        "SELECT deductible_no, transit_ref, cargo_class, effective_date, sum_insured, created_by "
        "FROM qnm.transit_deductible WHERE cargo_class = %s ORDER BY transit_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_transit_deductible_daily: %d rows', len(frame))
    return frame


