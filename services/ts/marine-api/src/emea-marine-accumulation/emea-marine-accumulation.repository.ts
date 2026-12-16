// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-accumulation - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaMarineAccumulation } from './emea-marine-accumulation.model';

export class EmeaMarineAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfDischarge(portOfDischarge: string): Promise<EmeaMarineAccumulation[]> {
    const { rows } = await this.pool.query<EmeaMarineAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", marine_ref AS "marineRef", quantity AS "quantity", treaty_ref AS "treatyRef" FROM qnm.emea_marine_accumulation WHERE port_of_discharge = $1 ORDER BY marine_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByPortOfDischarge2(portOfDischarge: string): Promise<EmeaMarineAccumulation[]> {
    const { rows } = await this.pool.query<EmeaMarineAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", marine_ref AS "marineRef", quantity AS "quantity", treaty_ref AS "treatyRef" FROM qnm.emea_marine_accumulation WHERE port_of_discharge = $1 ORDER BY marine_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<EmeaMarineAccumulation[]> {
    const { rows } = await this.pool.query<EmeaMarineAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", marine_ref AS "marineRef", quantity AS "quantity", treaty_ref AS "treatyRef" FROM qnm.emea_marine_accumulation WHERE quantity = $1 ORDER BY marine_ref LIMIT 500',
      [quantity],
    );
    return rows;
  }

}

/** Emea marine accumulation enriches so finance can reconcile. */
export function isEmeaMarineAccumulationWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine accumulation validates for the quarter-end accrual. */
export function isEmeaMarineAccumulationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

