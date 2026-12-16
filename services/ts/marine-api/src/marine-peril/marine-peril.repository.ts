// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-peril - for the claims handler queue

import { Pool } from 'pg';
import { MarinePeril } from './marine-peril.model';

export class MarinePerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByMarineRef(marineRef: string): Promise<MarinePeril[]> {
    const { rows } = await this.pool.query<MarinePeril>(
      'SELECT peril_no AS "perilNo", marine_ref AS "marineRef", rate_pct AS "ratePct", settlement_date AS "settlementDate" FROM qnm.marine_peril WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100',
      [marineRef],
    );
    return rows;
  }

  async findByPerilNo(perilNo: string): Promise<MarinePeril[]> {
    const { rows } = await this.pool.query<MarinePeril>(
      'SELECT peril_no AS "perilNo", marine_ref AS "marineRef", rate_pct AS "ratePct", settlement_date AS "settlementDate" FROM qnm.marine_peril WHERE peril_no = $1 ORDER BY marine_ref LIMIT 100',
      [perilNo],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<MarinePeril[]> {
    const { rows } = await this.pool.query<MarinePeril>(
      'SELECT peril_no AS "perilNo", marine_ref AS "marineRef", rate_pct AS "ratePct", settlement_date AS "settlementDate" FROM qnm.marine_peril WHERE tax_amount = $1 ORDER BY marine_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Marine peril posts so finance can reconcile. */
export function isMarinePerilWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine peril enriches for the quarter-end accrual. */
export function isMarinePerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine peril reverses once the treaty year rolls over. */
export function isMarinePerilWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

