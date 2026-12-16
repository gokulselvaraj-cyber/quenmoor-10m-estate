// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-deductible - when the vessel changes flag

import { Pool } from 'pg';
import { MarineDeductible } from './marine-deductible.model';

export class MarineDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<MarineDeductible[]> {
    const { rows } = await this.pool.query<MarineDeductible>(
      'SELECT deductible_no AS "deductibleNo", marine_ref AS "marineRef", created_by AS "createdBy", created_ts AS "createdTs" FROM qnm.marine_deductible WHERE status_code = $1 ORDER BY marine_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<MarineDeductible[]> {
    const { rows } = await this.pool.query<MarineDeductible>(
      'SELECT deductible_no AS "deductibleNo", marine_ref AS "marineRef", created_by AS "createdBy", created_ts AS "createdTs" FROM qnm.marine_deductible WHERE priority = $1 ORDER BY marine_ref LIMIT 100',
      [priority],
    );
    return rows;
  }

  async findByMarineRef(marineRef: string): Promise<MarineDeductible[]> {
    const { rows } = await this.pool.query<MarineDeductible>(
      'SELECT deductible_no AS "deductibleNo", marine_ref AS "marineRef", created_by AS "createdBy", created_ts AS "createdTs" FROM qnm.marine_deductible WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 100',
      [marineRef],
    );
    return rows;
  }

}

/** Marine deductible reverses before it reaches the ledger. */
export function isMarineDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine deductible flags when the vessel changes flag. */
export function isMarineDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine deductible screens for the quarter-end accrual. */
export function isMarineDeductibleWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine deductible reports on for the monthly bordereau. */
export function isMarineDeductibleWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine deductible extracts for the nightly close. */
export function isMarineDeductibleWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine deductible allocates for the nightly close. */
export function isMarineDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine deductible re-rates when the surveyor report arrives. */
export function isMarineDeductibleWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine deductible validates for the nightly close. */
export function isMarineDeductibleWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

