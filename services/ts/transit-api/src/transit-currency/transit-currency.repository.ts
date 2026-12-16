// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-currency - when the vessel changes flag

import { Pool } from 'pg';
import { TransitCurrency } from './transit-currency.model';

export class TransitCurrencyRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<TransitCurrency[]> {
    const { rows } = await this.pool.query<TransitCurrency>(
      'SELECT currency_no AS "currencyNo", transit_ref AS "transitRef", deductible_amount AS "deductibleAmount", cargo_class AS "cargoClass" FROM qnm.transit_currency WHERE priority = $1 ORDER BY transit_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByPriority2(priority: number): Promise<TransitCurrency[]> {
    const { rows } = await this.pool.query<TransitCurrency>(
      'SELECT currency_no AS "currencyNo", transit_ref AS "transitRef", deductible_amount AS "deductibleAmount", cargo_class AS "cargoClass" FROM qnm.transit_currency WHERE priority = $1 ORDER BY transit_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<TransitCurrency[]> {
    const { rows } = await this.pool.query<TransitCurrency>(
      'SELECT currency_no AS "currencyNo", transit_ref AS "transitRef", deductible_amount AS "deductibleAmount", cargo_class AS "cargoClass" FROM qnm.transit_currency WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100',
      [transitRef],
    );
    return rows;
  }

}

/** Transit currency allocates when the vessel changes flag. */
export function isTransitCurrencyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit currency flags when the surveyor report arrives. */
export function isTransitCurrencyWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit currency reports on so finance can reconcile. */
export function isTransitCurrencyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit currency recalculates for the nightly close. */
export function isTransitCurrencyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit currency enriches when the vessel changes flag. */
export function isTransitCurrencyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit currency screens for the quarter-end accrual. */
export function isTransitCurrencyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit currency validates when the surveyor report arrives. */
export function isTransitCurrencyWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit currency allocates when the surveyor report arrives. */
export function isTransitCurrencyWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit currency allocates so finance can reconcile. */
export function isTransitCurrencyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit currency allocates after the broker amends the slip. */
export function isTransitCurrencyWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

