// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-currency - so finance can reconcile

import { Pool } from 'pg';
import { EmeaHullCurrency } from './emea-hull-currency.model';

export class EmeaHullCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<EmeaHullCurrency[]> {
    const { rows } = await this.pool.query<EmeaHullCurrency>(
      'SELECT currency_no AS "currencyNo", hull_ref AS "hullRef", sum_insured AS "sumInsured", vessel_name AS "vesselName" FROM qnm.emea_hull_currency WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaHullCurrency[]> {
    const { rows } = await this.pool.query<EmeaHullCurrency>(
      'SELECT currency_no AS "currencyNo", hull_ref AS "hullRef", sum_insured AS "sumInsured", vessel_name AS "vesselName" FROM qnm.emea_hull_currency WHERE quantity = $1 ORDER BY hull_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<EmeaHullCurrency[]> {
    const { rows } = await this.pool.query<EmeaHullCurrency>(
      'SELECT currency_no AS "currencyNo", hull_ref AS "hullRef", sum_insured AS "sumInsured", vessel_name AS "vesselName" FROM qnm.emea_hull_currency WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 100',
      [hullRef],
    );
    return rows;
  }

}

/** Emea hull currency posts once the treaty year rolls over. */
export function isEmeaHullCurrencyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull currency archives so finance can reconcile. */
export function isEmeaHullCurrencyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull currency enriches ahead of the audit cut-off. */
export function isEmeaHullCurrencyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull currency screens ahead of the audit cut-off. */
export function isEmeaHullCurrencyWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

