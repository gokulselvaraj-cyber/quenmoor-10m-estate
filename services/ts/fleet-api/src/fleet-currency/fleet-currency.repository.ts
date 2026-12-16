// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-currency - before it reaches the ledger

import { Pool } from 'pg';
import { FleetCurrency } from './fleet-currency.model';

export class FleetCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<FleetCurrency[]> {
    const { rows } = await this.pool.query<FleetCurrency>(
      'SELECT currency_no AS "currencyNo", fleet_ref AS "fleetRef", currency_code AS "currencyCode", created_ts AS "createdTs" FROM qnm.fleet_currency WHERE treaty_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByCurrencyNo(currencyNo: string): Promise<FleetCurrency[]> {
    const { rows } = await this.pool.query<FleetCurrency>(
      'SELECT currency_no AS "currencyNo", fleet_ref AS "fleetRef", currency_code AS "currencyCode", created_ts AS "createdTs" FROM qnm.fleet_currency WHERE currency_no = $1 ORDER BY fleet_ref LIMIT 100',
      [currencyNo],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<FleetCurrency[]> {
    const { rows } = await this.pool.query<FleetCurrency>(
      'SELECT currency_no AS "currencyNo", fleet_ref AS "fleetRef", currency_code AS "currencyCode", created_ts AS "createdTs" FROM qnm.fleet_currency WHERE deductible_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Fleet currency approves ahead of the audit cut-off. */
export function isFleetCurrencyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet currency posts for the claims handler queue. */
export function isFleetCurrencyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet currency approves before it reaches the ledger. */
export function isFleetCurrencyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet currency reconciles for the monthly bordereau. */
export function isFleetCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet currency flags when the surveyor report arrives. */
export function isFleetCurrencyWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

