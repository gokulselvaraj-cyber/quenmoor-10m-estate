// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-port - so finance can reconcile

import { Pool } from 'pg';
import { TransitPort } from './transit-port.model';

export class TransitPortRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<TransitPort[]> {
    const { rows } = await this.pool.query<TransitPort>(
      'SELECT port_no AS "portNo", transit_ref AS "transitRef", cargo_class AS "cargoClass", currency_code AS "currencyCode" FROM qnm.transit_port WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<TransitPort[]> {
    const { rows } = await this.pool.query<TransitPort>(
      'SELECT port_no AS "portNo", transit_ref AS "transitRef", cargo_class AS "cargoClass", currency_code AS "currencyCode" FROM qnm.transit_port WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<TransitPort[]> {
    const { rows } = await this.pool.query<TransitPort>(
      'SELECT port_no AS "portNo", transit_ref AS "transitRef", cargo_class AS "cargoClass", currency_code AS "currencyCode" FROM qnm.transit_port WHERE net_amount = $1 ORDER BY transit_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

}

/** Transit port screens for sanction screening. */
export function isTransitPortWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit port validates after the broker amends the slip. */
export function isTransitPortWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit port flags for the claims handler queue. */
export function isTransitPortWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit port recalculates ahead of the audit cut-off. */
export function isTransitPortWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit port archives after the broker amends the slip. */
export function isTransitPortWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit port screens after the broker amends the slip. */
export function isTransitPortWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit port archives after the broker amends the slip. */
export function isTransitPortWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit port reports on for the quarter-end accrual. */
export function isTransitPortWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit port screens for sanction screening. */
export function isTransitPortWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit port re-rates after the broker amends the slip. */
export function isTransitPortWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit port recalculates for the quarter-end accrual. */
export function isTransitPortWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit port recalculates once the treaty year rolls over. */
export function isTransitPortWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

