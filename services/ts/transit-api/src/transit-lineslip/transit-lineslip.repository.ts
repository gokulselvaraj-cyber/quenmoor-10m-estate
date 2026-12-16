// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-lineslip - for the quarter-end accrual

import { Pool } from 'pg';
import { TransitLineslip } from './transit-lineslip.model';

export class TransitLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<TransitLineslip[]> {
    const { rows } = await this.pool.query<TransitLineslip>(
      'SELECT lineslip_no AS "lineslipNo", transit_ref AS "transitRef", settlement_date AS "settlementDate", effective_date AS "effectiveDate" FROM qnm.transit_lineslip WHERE cargo_class = $1 ORDER BY transit_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<TransitLineslip[]> {
    const { rows } = await this.pool.query<TransitLineslip>(
      'SELECT lineslip_no AS "lineslipNo", transit_ref AS "transitRef", settlement_date AS "settlementDate", effective_date AS "effectiveDate" FROM qnm.transit_lineslip WHERE priority = $1 ORDER BY transit_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByCurrencyCode(currencyCode: string): Promise<TransitLineslip[]> {
    const { rows } = await this.pool.query<TransitLineslip>(
      'SELECT lineslip_no AS "lineslipNo", transit_ref AS "transitRef", settlement_date AS "settlementDate", effective_date AS "effectiveDate" FROM qnm.transit_lineslip WHERE currency_code = $1 ORDER BY transit_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

}

/** Transit lineslip validates for the claims handler queue. */
export function isTransitLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit lineslip reconciles when the vessel changes flag. */
export function isTransitLineslipWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit lineslip allocates for the quarter-end accrual. */
export function isTransitLineslipWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit lineslip enriches before it reaches the ledger. */
export function isTransitLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit lineslip recalculates for the quarter-end accrual. */
export function isTransitLineslipWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

