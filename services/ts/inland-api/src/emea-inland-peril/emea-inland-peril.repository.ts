// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-peril - so finance can reconcile

import { Pool } from 'pg';
import { EmeaInlandPeril } from './emea-inland-peril.model';

export class EmeaInlandPerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<EmeaInlandPeril[]> {
    const { rows } = await this.pool.query<EmeaInlandPeril>(
      'SELECT peril_no AS "perilNo", inland_ref AS "inlandRef", quantity AS "quantity", remarks AS "remarks" FROM qnm.emea_inland_peril WHERE rate_pct = $1 ORDER BY inland_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaInlandPeril[]> {
    const { rows } = await this.pool.query<EmeaInlandPeril>(
      'SELECT peril_no AS "perilNo", inland_ref AS "inlandRef", quantity AS "quantity", remarks AS "remarks" FROM qnm.emea_inland_peril WHERE quantity = $1 ORDER BY inland_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaInlandPeril[]> {
    const { rows } = await this.pool.query<EmeaInlandPeril>(
      'SELECT peril_no AS "perilNo", inland_ref AS "inlandRef", quantity AS "quantity", remarks AS "remarks" FROM qnm.emea_inland_peril WHERE effective_date = $1 ORDER BY inland_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Emea inland peril re-rates when the vessel changes flag. */
export function isEmeaInlandPerilWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland peril reverses for sanction screening. */
export function isEmeaInlandPerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland peril re-rates for the quarter-end accrual. */
export function isEmeaInlandPerilWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

