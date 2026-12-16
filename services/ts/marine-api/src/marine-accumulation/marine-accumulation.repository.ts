// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-accumulation - for sanction screening

import { Pool } from 'pg';
import { MarineAccumulation } from './marine-accumulation.model';

export class MarineAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<MarineAccumulation[]> {
    const { rows } = await this.pool.query<MarineAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", marine_ref AS "marineRef", settlement_date AS "settlementDate", updated_ts AS "updatedTs" FROM qnm.marine_accumulation WHERE tax_amount = $1 ORDER BY marine_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByTaxAmount2(taxAmount: number): Promise<MarineAccumulation[]> {
    const { rows } = await this.pool.query<MarineAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", marine_ref AS "marineRef", settlement_date AS "settlementDate", updated_ts AS "updatedTs" FROM qnm.marine_accumulation WHERE tax_amount = $1 ORDER BY marine_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<MarineAccumulation[]> {
    const { rows } = await this.pool.query<MarineAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", marine_ref AS "marineRef", settlement_date AS "settlementDate", updated_ts AS "updatedTs" FROM qnm.marine_accumulation WHERE created_by = $1 ORDER BY marine_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Marine accumulation recalculates for the nightly close. */
export function isMarineAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine accumulation loads when the vessel changes flag. */
export function isMarineAccumulationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine accumulation enriches ahead of the audit cut-off. */
export function isMarineAccumulationWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine accumulation flags for the nightly close. */
export function isMarineAccumulationWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

