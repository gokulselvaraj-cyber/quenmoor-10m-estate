// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-adjuster - before it reaches the ledger

import { Pool } from 'pg';
import { InlandAdjuster } from './inland-adjuster.model';

export class InlandAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findByQuantity(quantity: number): Promise<InlandAdjuster[]> {
    const { rows } = await this.pool.query<InlandAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", treaty_ref AS "treatyRef" FROM qnm.inland_adjuster WHERE quantity = $1 ORDER BY inland_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<InlandAdjuster[]> {
    const { rows } = await this.pool.query<InlandAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", treaty_ref AS "treatyRef" FROM qnm.inland_adjuster WHERE created_ts = $1 ORDER BY inland_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<InlandAdjuster[]> {
    const { rows } = await this.pool.query<InlandAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", inland_ref AS "inlandRef", tax_amount AS "taxAmount", treaty_ref AS "treatyRef" FROM qnm.inland_adjuster WHERE tax_amount = $1 ORDER BY inland_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

}

/** Inland adjuster recalculates for sanction screening. */
export function isInlandAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

