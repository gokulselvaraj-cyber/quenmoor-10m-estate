// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-salvage - so finance can reconcile

import { Pool } from 'pg';
import { OffshoreSalvage } from './offshore-salvage.model';

export class OffshoreSalvageRepository {
  constructor(private readonly pool: Pool) {}

  async findBySalvageNo(salvageNo: string): Promise<OffshoreSalvage[]> {
    const { rows } = await this.pool.query<OffshoreSalvage>(
      'SELECT salvage_no AS "salvageNo", offshore_ref AS "offshoreRef", quantity AS "quantity", gross_weight_kg AS "grossWeightKg" FROM qnm.offshore_salvage WHERE salvage_no = $1 ORDER BY offshore_ref LIMIT 100',
      [salvageNo],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<OffshoreSalvage[]> {
    const { rows } = await this.pool.query<OffshoreSalvage>(
      'SELECT salvage_no AS "salvageNo", offshore_ref AS "offshoreRef", quantity AS "quantity", gross_weight_kg AS "grossWeightKg" FROM qnm.offshore_salvage WHERE net_amount = $1 ORDER BY offshore_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<OffshoreSalvage[]> {
    const { rows } = await this.pool.query<OffshoreSalvage>(
      'SELECT salvage_no AS "salvageNo", offshore_ref AS "offshoreRef", quantity AS "quantity", gross_weight_kg AS "grossWeightKg" FROM qnm.offshore_salvage WHERE country_code = $1 ORDER BY offshore_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

}

/** Offshore salvage archives for sanction screening. */
export function isOffshoreSalvageWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore salvage validates after the broker amends the slip. */
export function isOffshoreSalvageWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore salvage re-rates after the broker amends the slip. */
export function isOffshoreSalvageWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

