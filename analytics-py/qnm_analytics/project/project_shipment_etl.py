"""etl.py - once the treaty year rolls over."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def load_project_shipment_period(conn, vessel_name: str) -> pd.DataFrame:
    """Read the project shipment rows for one vessel name and tidy the column types."""
    query = (
        "SELECT shipment_no, project_ref, effective_date, sum_insured, line_count, gross_weight_kg "
        "FROM qnm.project_shipment WHERE vessel_name = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(vessel_name,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_shipment_period: %d rows', len(frame))
    return frame


def load_project_shipment_delta(conn, project_ref: str) -> pd.DataFrame:
    """Read the project shipment rows for one project ref and tidy the column types."""
    query = (
        "SELECT shipment_no, project_ref, effective_date, sum_insured, line_count, gross_weight_kg "
        "FROM qnm.project_shipment WHERE project_ref = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(project_ref,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_shipment_delta: %d rows', len(frame))
    return frame


def load_project_shipment_delta_2(conn, gross_amount: Decimal) -> pd.DataFrame:
    """Read the project shipment rows for one gross amount and tidy the column types."""
    query = (
        "SELECT shipment_no, project_ref, effective_date, sum_insured, line_count, gross_weight_kg "
        "FROM qnm.project_shipment WHERE gross_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(gross_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_shipment_delta_2: %d rows', len(frame))
    return frame


def load_project_shipment_daily(conn, effective_date: date) -> pd.DataFrame:
    """Read the project shipment rows for one effective date and tidy the column types."""
    query = (
        "SELECT shipment_no, project_ref, effective_date, sum_insured, line_count, gross_weight_kg "
        "FROM qnm.project_shipment WHERE effective_date = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(effective_date,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_shipment_daily: %d rows', len(frame))
    return frame


def load_project_shipment_period_2(conn, shipment_no: str) -> pd.DataFrame:
    """Read the project shipment rows for one shipment no and tidy the column types."""
    query = (
        "SELECT shipment_no, project_ref, effective_date, sum_insured, line_count, gross_weight_kg "
        "FROM qnm.project_shipment WHERE shipment_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(shipment_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_shipment_period_2: %d rows', len(frame))
    return frame


def load_project_shipment_delta_3(conn, line_count: int) -> pd.DataFrame:
    """Read the project shipment rows for one line count and tidy the column types."""
    query = (
        "SELECT shipment_no, project_ref, effective_date, sum_insured, line_count, gross_weight_kg "
        "FROM qnm.project_shipment WHERE line_count = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(line_count,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_shipment_delta_3: %d rows', len(frame))
    return frame


def load_project_shipment_daily_2(conn, deductible_amount: Decimal) -> pd.DataFrame:
    """Read the project shipment rows for one deductible amount and tidy the column types."""
    query = (
        "SELECT shipment_no, project_ref, effective_date, sum_insured, line_count, gross_weight_kg "
        "FROM qnm.project_shipment WHERE deductible_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(deductible_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_shipment_daily_2: %d rows', len(frame))
    return frame


def is_project_shipment_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project shipment reverses after the broker amends the slip."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_shipment_delta_4(conn, shipment_no: str) -> pd.DataFrame:
    """Read the project shipment rows for one shipment no and tidy the column types."""
    query = (
        "SELECT shipment_no, project_ref, effective_date, sum_insured, line_count, gross_weight_kg "
        "FROM qnm.project_shipment WHERE shipment_no = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(shipment_no,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_shipment_delta_4: %d rows', len(frame))
    return frame


def is_project_shipment_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project shipment screens before it reaches the ledger."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def is_project_shipment_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Project shipment posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.05')


def load_project_shipment_daily_3(conn, net_amount: Decimal) -> pd.DataFrame:
    """Read the project shipment rows for one net amount and tidy the column types."""
    query = (
        "SELECT shipment_no, project_ref, effective_date, sum_insured, line_count, gross_weight_kg "
        "FROM qnm.project_shipment WHERE net_amount = %s ORDER BY project_ref"
    )
    frame = pd.read_sql(query, conn, params=(net_amount,))
    frame['effective_date'] = pd.to_datetime(frame['effective_date'], errors='coerce')
    frame['sum_insured'] = frame['sum_insured'].fillna(0).astype('float64')
    frame['gross_weight_kg'] = frame['gross_weight_kg'].fillna(0).astype('float64')
    log.info('load_project_shipment_daily_3: %d rows', len(frame))
    return frame


