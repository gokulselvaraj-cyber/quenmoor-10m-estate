// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-depot - so finance can reconcile

import { Pool } from 'pg';
import { ApacMarineDepot } from './apac-marine-depot.model';

export class ApacMarineDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findByCurrencyCode(currencyCode: string): Promise<ApacMarineDepot[]> {
    const { rows } = await this.pool.query<ApacMarineDepot>(
      'SELECT depot_no AS "depotNo", marine_ref AS "marineRef", reserve_amount AS "reserveAmount", line_count AS "lineCount" FROM qnm.apac_marine_depot WHERE currency_code = $1 ORDER BY marine_ref LIMIT 100',
      [currencyCode],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacMarineDepot[]> {
    const { rows } = await this.pool.query<ApacMarineDepot>(
      'SELECT depot_no AS "depotNo", marine_ref AS "marineRef", reserve_amount AS "reserveAmount", line_count AS "lineCount" FROM qnm.apac_marine_depot WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacMarineDepot[]> {
    const { rows } = await this.pool.query<ApacMarineDepot>(
      'SELECT depot_no AS "depotNo", marine_ref AS "marineRef", reserve_amount AS "reserveAmount", line_count AS "lineCount" FROM qnm.apac_marine_depot WHERE remarks = $1 ORDER BY marine_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Apac marine depot posts for sanction screening. */
export function isApacMarineDepotWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine depot loads when the vessel changes flag. */
export function isApacMarineDepotWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac marine depot loads for the quarter-end accrual. */
export function isApacMarineDepotWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine depot validates for the claims handler queue. */
export function isApacMarineDepotWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

