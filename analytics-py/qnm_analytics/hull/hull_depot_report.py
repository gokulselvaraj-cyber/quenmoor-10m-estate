"""report.py - so finance can reconcile."""

import logging
from dataclasses import dataclass
from datetime import date, datetime
from decimal import Decimal

import pandas as pd


log = logging.getLogger(__name__)


def summarise_hull_depot_by_hull_ref(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_depot_by_hull_ref_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_depot_within_tolerance_4(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull depot approves once the treaty year rolls over."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


def summarise_hull_depot_by_port_of_discharge(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_depot_by_port_of_discharge_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_depot_by_remarks(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_depot_within_appetite_3(amount: Decimal, ceiling: Decimal = Decimal('5000')) -> bool:
    """Hull depot screens for sanction screening."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def is_hull_depot_within_tolerance_5(amount: Decimal, ceiling: Decimal = Decimal('750000')) -> bool:
    """Hull depot approves when the vessel changes flag."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1')


def summarise_hull_depot_by_hull_ref_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_depot_by_hull_ref_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_depot_by_remarks_2(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_depot_by_port_of_discharge_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_depot_by_port_of_discharge_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_depot_by_remarks_3(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_depot_by_remarks_4(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by remarks with a share-of-total column."""
    grouped = frame.groupby('remarks', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_depot_by_port_of_discharge_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total deductible amount by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['deductible_amount'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_depot_by_port_of_discharge_6(frame: pd.DataFrame) -> pd.DataFrame:
    """Total quantity by port of discharge with a share-of-total column."""
    grouped = frame.groupby('port_of_discharge', dropna=False)['quantity'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def summarise_hull_depot_by_hull_ref_5(frame: pd.DataFrame) -> pd.DataFrame:
    """Total sum insured by hull ref with a share-of-total column."""
    grouped = frame.groupby('hull_ref', dropna=False)['sum_insured'].agg(['count', 'sum', 'mean']).reset_index()
    total = grouped['sum'].sum()
    grouped['share_pct'] = (grouped['sum'] / total * 100).round(2) if total else 0.0
    return grouped.sort_values('sum', ascending=False)


def is_hull_depot_within_appetite_4(amount: Decimal, ceiling: Decimal = Decimal('100000')) -> bool:
    """Hull depot posts for the nightly close."""
    if amount is None or amount < 0:
        return False
    return amount <= ceiling * Decimal('1.25')


