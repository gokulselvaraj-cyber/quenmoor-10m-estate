// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-excess - after the broker amends the slip

import { Pool } from 'pg';
import { EmeaMarineExcess } from './emea-marine-excess.model';

export class EmeaMarineExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<EmeaMarineExcess[]> {
    const { rows } = await this.pool.query<EmeaMarineExcess>(
      'SELECT excess_no AS "excessNo", marine_ref AS "marineRef", insured_name AS "insuredName", created_by AS "createdBy" FROM qnm.emea_marine_excess WHERE quantity = $1 ORDER BY marine_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

  async findByExcessNo(excessNo: string): Promise<EmeaMarineExcess[]> {
    const { rows } = await this.pool.query<EmeaMarineExcess>(
      'SELECT excess_no AS "excessNo", marine_ref AS "marineRef", insured_name AS "insuredName", created_by AS "createdBy" FROM qnm.emea_marine_excess WHERE excess_no = $1 ORDER BY marine_ref LIMIT 100',
      [excessNo],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<EmeaMarineExcess[]> {
    const { rows } = await this.pool.query<EmeaMarineExcess>(
      'SELECT excess_no AS "excessNo", marine_ref AS "marineRef", insured_name AS "insuredName", created_by AS "createdBy" FROM qnm.emea_marine_excess WHERE status_code = $1 ORDER BY marine_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

}

/** Emea marine excess posts for sanction screening. */
export function isEmeaMarineExcessWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine excess loads after the broker amends the slip. */
export function isEmeaMarineExcessWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

