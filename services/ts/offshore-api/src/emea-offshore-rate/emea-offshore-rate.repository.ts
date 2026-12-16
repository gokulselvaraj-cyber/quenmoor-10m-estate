// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-rate - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaOffshoreRate } from './emea-offshore-rate.model';

export class EmeaOffshoreRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<EmeaOffshoreRate[]> {
    const { rows } = await this.pool.query<EmeaOffshoreRate>(
      'SELECT rate_no AS "rateNo", offshore_ref AS "offshoreRef", status_code AS "statusCode", quantity AS "quantity" FROM qnm.emea_offshore_rate WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaOffshoreRate[]> {
    const { rows } = await this.pool.query<EmeaOffshoreRate>(
      'SELECT rate_no AS "rateNo", offshore_ref AS "offshoreRef", status_code AS "statusCode", quantity AS "quantity" FROM qnm.emea_offshore_rate WHERE sum_insured = $1 ORDER BY offshore_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByTreatyRef2(treatyRef: string): Promise<EmeaOffshoreRate[]> {
    const { rows } = await this.pool.query<EmeaOffshoreRate>(
      'SELECT rate_no AS "rateNo", offshore_ref AS "offshoreRef", status_code AS "statusCode", quantity AS "quantity" FROM qnm.emea_offshore_rate WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Emea offshore rate allocates once the treaty year rolls over. */
export function isEmeaOffshoreRateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore rate recalculates after the broker amends the slip. */
export function isEmeaOffshoreRateWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore rate reconciles so finance can reconcile. */
export function isEmeaOffshoreRateWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

