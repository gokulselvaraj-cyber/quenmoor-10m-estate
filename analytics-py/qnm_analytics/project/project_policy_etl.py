"""etl.py - for the monthly bordereau."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def is_project_policy_within_limit_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Project policy allocates ahead of the audit cut-off."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_policy_delta(conn, gross_weight_kg: Decimal) -> pd.DataFrame:
    """Read the project policy rows for one gross weight kg and tidy the column types."""
    query = (
        "SELECT policy_no, project_ref, effective_date, insured_name, port_of_loading, quantity "
        "FROM qnm.project_policy WHERE gross_weight_kg = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_weight_kg,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_policy_delta: %d rows', len(frame))
    return frame


def load_project_policy_delta_2(conn, quantity: int) -> pd.DataFrame:
    """Read the project policy rows for one quantity and tidy the column types."""
    query = (
        "SELECT policy_no, project_ref, effective_date, insured_name, port_of_loading, quantity "
        "FROM qnm.project_policy WHERE quantity = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(quantity,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_policy_delta_2: %d rows', len(frame))
    return frame


def load_project_policy_period(conn, effective_date: date) -> pd.DataFrame:
    """Read the project policy rows for one effective date and tidy the column types."""
    query = (
        "SELECT policy_no, project_ref, effective_date, insured_name, port_of_loading, quantity "
        "FROM qnm.project_policy WHERE effective_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_policy_period: %d rows', len(frame))
    return frame


def load_project_policy_period_2(conn, lien_flag: bool) -> pd.DataFrame:
    """Read the project policy rows for one lien flag and tidy the column types."""
    query = (
        "SELECT policy_no, project_ref, effective_date, insured_name, port_of_loading, quantity "
        "FROM qnm.project_policy WHERE lien_flag = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(lien_flag,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_policy_period_2: %d rows', len(frame))
    return frame


def is_project_policy_within_tolerance_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project policy screens so finance can reconcile."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def load_project_policy_daily(conn, effective_date: date) -> pd.DataFrame:
    """Read the project policy rows for one effective date and tidy the column types."""
    query = (
        "SELECT policy_no, project_ref, effective_date, insured_name, port_of_loading, quantity "
        "FROM qnm.project_policy WHERE effective_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    log.info('load_project_policy_daily: %d rows', len(frame))
    return frame


