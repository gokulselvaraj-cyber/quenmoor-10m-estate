"""etl.py - after the broker amends the slip."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_offshore_renewal_delta(conn, rate_pct: Decimal) -> pd.DataFrame:
    """Read the offshore renewal rows for one rate pct and tidy the column types."""
    query = (
        "SELECT renewal_no, offshore_ref, priority, created_by, sum_insured, tax_amount "
        "FROM qnm.offshore_renewal WHERE rate_pct = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(rate_pct,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_renewal_delta: %d rows', len(frame))
    return frame


def load_offshore_renewal_delta_2(conn, sum_insured: Decimal) -> pd.DataFrame:
    """Read the offshore renewal rows for one sum insured and tidy the column types."""
    query = (
        "SELECT renewal_no, offshore_ref, priority, created_by, sum_insured, tax_amount "
        "FROM qnm.offshore_renewal WHERE sum_insured = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(sum_insured,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_renewal_delta_2: %d rows', len(frame))
    return frame


def load_offshore_renewal_period(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the offshore renewal rows for one net amount and tidy the column types."""
    query = (
        "SELECT renewal_no, offshore_ref, priority, created_by, sum_insured, tax_amount "
        "FROM qnm.offshore_renewal WHERE net_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_renewal_period: %d rows', len(frame))
    return frame


def load_offshore_renewal_open(conn, tax_amount: Decimal) -> pd.DataFrame:
    """Read the offshore renewal rows for one tax amount and tidy the column types."""
    query = (
        "SELECT renewal_no, offshore_ref, priority, created_by, sum_insured, tax_amount "
        "FROM qnm.offshore_renewal WHERE tax_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(tax_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_renewal_open: %d rows', len(frame))
    return frame


def is_offshore_renewal_within_tolerance_9(amount: Decimal, ceiling: Decimal = Decimal('25000')) -> bool:
    """Offshore renewal recalculates for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_offshore_renewal_delta_3(conn, renewal_no: str) -> pd.DataFrame:
    """Read the offshore renewal rows for one renewal no and tidy the column types."""
    query = (
        "SELECT renewal_no, offshore_ref, priority, created_by, sum_insured, tax_amount "
        "FROM qnm.offshore_renewal WHERE renewal_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(renewal_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_renewal_delta_3: %d rows', len(frame))
    return frame


def load_offshore_renewal_period_2(conn, renewal_no: str) -> pd.DataFrame:
    """Read the offshore renewal rows for one renewal no and tidy the column types."""
    query = (
        "SELECT renewal_no, offshore_ref, priority, created_by, sum_insured, tax_amount "
        "FROM qnm.offshore_renewal WHERE renewal_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(renewal_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_renewal_period_2: %d rows', len(frame))
    return frame


def load_offshore_renewal_period_3(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the offshore renewal rows for one net amount and tidy the column types."""
    query = (
        "SELECT renewal_no, offshore_ref, priority, created_by, sum_insured, tax_amount "
        "FROM qnm.offshore_renewal WHERE net_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_renewal_period_3: %d rows', len(frame))
    return frame


def is_offshore_renewal_within_tolerance_10(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Offshore renewal recalculates before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_offshore_renewal_delta_4(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the offshore renewal rows for one gross amount and tidy the column types."""
    query = (
        "SELECT renewal_no, offshore_ref, priority, created_by, sum_insured, tax_amount "
        "FROM qnm.offshore_renewal WHERE gross_amount = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_renewal_delta_4: %d rows', len(frame))
    return frame


def load_offshore_renewal_period_4(conn, renewal_no: str) -> pd.DataFrame:
    """Read the offshore renewal rows for one renewal no and tidy the column types."""
    query = (
        "SELECT renewal_no, offshore_ref, priority, created_by, sum_insured, tax_amount "
        "FROM qnm.offshore_renewal WHERE renewal_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(renewal_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_renewal_period_4: %d rows', len(frame))
    return frame


def load_offshore_renewal_period_5(conn, renewal_no: str) -> pd.DataFrame:
    """Read the offshore renewal rows for one renewal no and tidy the column types."""
    query = (
        "SELECT renewal_no, offshore_ref, priority, created_by, sum_insured, tax_amount "
        "FROM qnm.offshore_renewal WHERE renewal_no = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(renewal_no,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_renewal_period_5: %d rows', len(frame))
    return frame


def load_offshore_renewal_open_2(conn, priority: int) -> pd.DataFrame:
    """Read the offshore renewal rows for one priority and tidy the column types."""
    query = (
        "SELECT renewal_no, offshore_ref, priority, created_by, sum_insured, tax_amount "
        "FROM qnm.offshore_renewal WHERE priority = %s ORDER BY offshore_ref"
    )
    frame = pd.read_sql(query, conn, params=(priority,))
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['tax_amount'] = frame['tax_amount'].fillna(0).astype('float64')
    log.info('load_offshore_renewal_open_2: %d rows', len(frame))
    return frame


