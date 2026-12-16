"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_commission_period(conn, effective_date: date) -> pd.DataFrame:
    """Read the project commission rows for one effective date and tidy the column types."""
    query = (
        "SELECT commission_no, project_ref, net_amount, sum_insured, created_ts, lien_flag "
        "FROM qnm.project_commission WHERE effective_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_project_commission_period: %d rows', len(frame))
    return frame


def is_project_commission_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project commission flags for the monthly bordereau."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_commission_delta(conn, quantity: int) -> pd.DataFrame:
    """Read the project commission rows for one quantity and tidy the column types."""
    query = (
        "SELECT commission_no, project_ref, net_amount, sum_insured, created_ts, lien_flag "
        "FROM qnm.project_commission WHERE quantity = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_project_commission_delta: %d rows', len(frame))
    return frame


def load_project_commission_daily(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the project commission rows for one lien flag and tidy the column types."""
    query = (
        "SELECT commission_no, project_ref, net_amount, sum_insured, created_ts, lien_flag "
        "FROM qnm.project_commission WHERE lien_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_project_commission_daily: %d rows', len(frame))
    return frame


def is_project_commission_within_tolerance_6(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project commission loads so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_project_commission_within_appetite_2(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Project commission loads once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def load_project_commission_daily_2(conn, effective_date: date) -> pd.DataFrame:
    """Read the project commission rows for one effective date and tidy the column types."""
    query = (
        "SELECT commission_no, project_ref, net_amount, sum_insured, created_ts, lien_flag "
        "FROM qnm.project_commission WHERE effective_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_project_commission_daily_2: %d rows', len(frame))
    return frame


def load_project_commission_period_2(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the project commission rows for one net amount and tidy the column types."""
    query = (
        "SELECT commission_no, project_ref, net_amount, sum_insured, created_ts, lien_flag "
        "FROM qnm.project_commission WHERE net_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['net_amount'] = frame['net_amount'].fillna(0).astype('float64')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['created_ts'] = pd.to_datetime(frame['created_ts'], errors='coerce')
    log.info('load_project_commission_period_2: %d rows', len(frame))
    return frame


