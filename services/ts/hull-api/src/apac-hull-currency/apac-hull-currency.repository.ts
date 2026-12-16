// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-hull-currency - so finance can reconcile

import { Pool } from 'pg';
import { ApacHullCurrency } from './apac-hull-currency.model';

export class ApacHullCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<ApacHullCurrency[]> {
    const { rows } = await this.pool.query<ApacHullCurrency>(
      'SELECT currency_no AS "currencyNo", hull_ref AS "hullRef", created_ts AS "createdTs", cargo_class AS "cargoClass" FROM qnm.apac_hull_currency WHERE net_amount = $1 ORDER BY hull_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacHullCurrency[]> {
    const { rows } = await this.pool.query<ApacHullCurrency>(
      'SELECT currency_no AS "currencyNo", hull_ref AS "hullRef", created_ts AS "createdTs", cargo_class AS "cargoClass" FROM qnm.apac_hull_currency WHERE created_ts = $1 ORDER BY hull_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByCreatedTs2(createdTs: string): Promise<ApacHullCurrency[]> {
    const { rows } = await this.pool.query<ApacHullCurrency>(
      'SELECT currency_no AS "currencyNo", hull_ref AS "hullRef", created_ts AS "createdTs", cargo_class AS "cargoClass" FROM qnm.apac_hull_currency WHERE created_ts = $1 ORDER BY hull_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

}

/** Apac hull currency flags once the treaty year rolls over. */
export function isApacHullCurrencyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull currency reconciles for the quarter-end accrual. */
export function isApacHullCurrencyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac hull currency loads after the broker amends the slip. */
export function isApacHullCurrencyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

