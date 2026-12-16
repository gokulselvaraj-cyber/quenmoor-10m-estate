// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-accumulation - before it reaches the ledger

import { Pool } from 'pg';
import { ApacOffshoreAccumulation } from './apac-offshore-accumulation.model';

export class ApacOffshoreAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByAccumulationNo(accumulationNo: string): Promise<ApacOffshoreAccumulation[]> {
    const { rows } = await this.pool.query<ApacOffshoreAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", offshore_ref AS "offshoreRef", country_code AS "countryCode", cancelled_flag AS "cancelledFlag" FROM qnm.apac_offshore_accumulation WHERE accumulation_no = $1 ORDER BY offshore_ref LIMIT 500',
      [accumulationNo],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<ApacOffshoreAccumulation[]> {
    const { rows } = await this.pool.query<ApacOffshoreAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", offshore_ref AS "offshoreRef", country_code AS "countryCode", cancelled_flag AS "cancelledFlag" FROM qnm.apac_offshore_accumulation WHERE country_code = $1 ORDER BY offshore_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByAccumulationNo2(accumulationNo: string): Promise<ApacOffshoreAccumulation[]> {
    const { rows } = await this.pool.query<ApacOffshoreAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", offshore_ref AS "offshoreRef", country_code AS "countryCode", cancelled_flag AS "cancelledFlag" FROM qnm.apac_offshore_accumulation WHERE accumulation_no = $1 ORDER BY offshore_ref LIMIT 100',
      [accumulationNo],
    );
    return rows;
  }

}

/** Apac offshore accumulation recalculates for the quarter-end accrual. */
export function isApacOffshoreAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore accumulation archives after the broker amends the slip. */
export function isApacOffshoreAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore accumulation reconciles before it reaches the ledger. */
export function isApacOffshoreAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

