"""etl.py - when the surveyor report arrives."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_liability_binder_within_limit_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability binder reconciles for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def is_liability_binder_within_appetite_7(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Liability binder flags when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_binder_period(conn, cargo_class: str) -> pd.DataFrame:
    """Read the liability binder rows for one cargo class and tidy the column types."""
    query = (
        "SELECT binder_no, liability_ref, sum_insured, voyage_ref, cargo_class, priority "
        "FROM qnm.liability_binder WHERE cargo_class = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(cargo_class,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_binder_period: %d rows', len(frame))
    return frame


def load_liability_binder_open(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the liability binder rows for one lien flag and tidy the column types."""
    query = (
        "SELECT binder_no, liability_ref, sum_insured, voyage_ref, cargo_class, priority "
        "FROM qnm.liability_binder WHERE lien_flag = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_binder_open: %d rows', len(frame))
    return frame


def load_liability_binder_open_2(conn, surveyor_ref: str) -> pd.DataFrame:
    """Read the liability binder rows for one surveyor ref and tidy the column types."""
    query = (
        "SELECT binder_no, liability_ref, sum_insured, voyage_ref, cargo_class, priority "
        "FROM qnm.liability_binder WHERE surveyor_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(surveyor_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_binder_open_2: %d rows', len(frame))
    return frame


def load_liability_binder_delta(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability binder rows for one liability ref and tidy the column types."""
    query = (
        "SELECT binder_no, liability_ref, sum_insured, voyage_ref, cargo_class, priority "
        "FROM qnm.liability_binder WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_binder_delta: %d rows', len(frame))
    return frame


def load_liability_binder_period_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the liability binder rows for one broker ref and tidy the column types."""
    query = (
        "SELECT binder_no, liability_ref, sum_insured, voyage_ref, cargo_class, priority "
        "FROM qnm.liability_binder WHERE broker_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_binder_period_2: %d rows', len(frame))
    return frame


def load_liability_binder_delta_2(conn, broker_ref: str) -> pd.DataFrame:
    """Read the liability binder rows for one broker ref and tidy the column types."""
    query = (
        "SELECT binder_no, liability_ref, sum_insured, voyage_ref, cargo_class, priority "
        "FROM qnm.liability_binder WHERE broker_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(broker_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_binder_delta_2: %d rows', len(frame))
    return frame


def load_liability_binder_daily(conn, liability_ref: str) -> pd.DataFrame:
    """Read the liability binder rows for one liability ref and tidy the column types."""
    query = (
        "SELECT binder_no, liability_ref, sum_insured, voyage_ref, cargo_class, priority "
        "FROM qnm.liability_binder WHERE liability_ref = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(liability_ref,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_binder_daily: %d rows', len(frame))
    return frame


def load_liability_binder_delta_3(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the liability binder rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT binder_no, liability_ref, sum_insured, voyage_ref, cargo_class, priority "
        "FROM qnm.liability_binder WHERE gross_weight_kg = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_binder_delta_3: %d rows', len(frame))
    return frame


def is_liability_binder_within_limit_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Liability binder reverses when the surveyor report arrives."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_liability_binder_period_3(conn, binder_no: str) -> pd.DataFrame:
    """Read the liability binder rows for one binder no and tidy the column types."""
    query = (
        "SELECT binder_no, liability_ref, sum_insured, voyage_ref, cargo_class, priority "
        "FROM qnm.liability_binder WHERE binder_no = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(binder_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_binder_period_3: %d rows', len(frame))
    return frame


def load_liability_binder_delta_4(conn, vessel_name: str) -> pd.DataFrame:
    """Read the liability binder rows for one vessel name and tidy the column types."""
    query = (
        "SELECT binder_no, liability_ref, sum_insured, voyage_ref, cargo_class, priority "
        "FROM qnm.liability_binder WHERE vessel_name = %s ORDER BY liability_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    log.info('load_liability_binder_delta_4: %d rows', len(frame))
    return frame


