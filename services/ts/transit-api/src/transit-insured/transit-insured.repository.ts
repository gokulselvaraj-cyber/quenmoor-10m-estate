// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-insured - for the nightly close

import { Pool } from 'pg';
import { TransitInsured } from './transit-insured.model';

export class TransitInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<TransitInsured[]> {
    const { rows } = await this.pool.query<TransitInsured>(
      'SELECT insured_no AS "insuredNo", transit_ref AS "transitRef", remarks AS "remarks", effective_date AS "effectiveDate" FROM qnm.transit_insured WHERE approved_flag = $1 ORDER BY transit_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<TransitInsured[]> {
    const { rows } = await this.pool.query<TransitInsured>(
      'SELECT insured_no AS "insuredNo", transit_ref AS "transitRef", remarks AS "remarks", effective_date AS "effectiveDate" FROM qnm.transit_insured WHERE created_by = $1 ORDER BY transit_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByCreatedBy2(createdBy: string): Promise<TransitInsured[]> {
    const { rows } = await this.pool.query<TransitInsured>(
      'SELECT insured_no AS "insuredNo", transit_ref AS "transitRef", remarks AS "remarks", effective_date AS "effectiveDate" FROM qnm.transit_insured WHERE created_by = $1 ORDER BY transit_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Transit insured loads for the nightly close. */
export function isTransitInsuredWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit insured recalculates when the vessel changes flag. */
export function isTransitInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit insured posts for the quarter-end accrual. */
export function isTransitInsuredWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit insured reports on for the monthly bordereau. */
export function isTransitInsuredWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

