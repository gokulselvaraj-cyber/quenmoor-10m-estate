// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-exclusion - for the nightly close

import { Pool } from 'pg';
import { TransitExclusion } from './transit-exclusion.model';

export class TransitExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<TransitExclusion[]> {
    const { rows } = await this.pool.query<TransitExclusion>(
      'SELECT exclusion_no AS "exclusionNo", transit_ref AS "transitRef", status_code AS "statusCode", quantity AS "quantity" FROM qnm.transit_exclusion WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByDeductibleAmount2(deductibleAmount: number): Promise<TransitExclusion[]> {
    const { rows } = await this.pool.query<TransitExclusion>(
      'SELECT exclusion_no AS "exclusionNo", transit_ref AS "transitRef", status_code AS "statusCode", quantity AS "quantity" FROM qnm.transit_exclusion WHERE deductible_amount = $1 ORDER BY transit_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<TransitExclusion[]> {
    const { rows } = await this.pool.query<TransitExclusion>(
      'SELECT exclusion_no AS "exclusionNo", transit_ref AS "transitRef", status_code AS "statusCode", quantity AS "quantity" FROM qnm.transit_exclusion WHERE created_by = $1 ORDER BY transit_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Transit exclusion posts for the nightly close. */
export function isTransitExclusionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit exclusion screens for the monthly bordereau. */
export function isTransitExclusionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit exclusion reports on after the broker amends the slip. */
export function isTransitExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit exclusion loads once the treaty year rolls over. */
export function isTransitExclusionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

