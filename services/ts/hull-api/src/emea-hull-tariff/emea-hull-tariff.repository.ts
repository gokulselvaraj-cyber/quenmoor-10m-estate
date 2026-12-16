// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-tariff - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaHullTariff } from './emea-hull-tariff.model';

export class EmeaHullTariffRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaHullTariff[]> {
    const { rows } = await this.pool.query<EmeaHullTariff>(
      'SELECT tariff_no AS "tariffNo", hull_ref AS "hullRef", rate_pct AS "ratePct", line_count AS "lineCount" FROM qnm.emea_hull_tariff WHERE deductible_amount = $1 ORDER BY hull_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaHullTariff[]> {
    const { rows } = await this.pool.query<EmeaHullTariff>(
      'SELECT tariff_no AS "tariffNo", hull_ref AS "hullRef", rate_pct AS "ratePct", line_count AS "lineCount" FROM qnm.emea_hull_tariff WHERE broker_ref = $1 ORDER BY hull_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<EmeaHullTariff[]> {
    const { rows } = await this.pool.query<EmeaHullTariff>(
      'SELECT tariff_no AS "tariffNo", hull_ref AS "hullRef", rate_pct AS "ratePct", line_count AS "lineCount" FROM qnm.emea_hull_tariff WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Emea hull tariff validates once the treaty year rolls over. */
export function isEmeaHullTariffWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull tariff screens for the quarter-end accrual. */
export function isEmeaHullTariffWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull tariff archives when the vessel changes flag. */
export function isEmeaHullTariffWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull tariff reports on for the quarter-end accrual. */
export function isEmeaHullTariffWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull tariff validates when the vessel changes flag. */
export function isEmeaHullTariffWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

