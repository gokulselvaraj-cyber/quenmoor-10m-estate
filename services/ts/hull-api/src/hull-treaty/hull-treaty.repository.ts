// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-treaty - when the surveyor report arrives

import { Pool } from 'pg';
import { HullTreaty } from './hull-treaty.model';

export class HullTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyNo(treatyNo: string): Promise<HullTreaty[]> {
    const { rows } = await this.pool.query<HullTreaty>(
      'SELECT treaty_no AS "treatyNo", hull_ref AS "hullRef", sum_insured AS "sumInsured", settlement_date AS "settlementDate" FROM qnm.hull_treaty WHERE treaty_no = $1 ORDER BY hull_ref LIMIT 100',
      [treatyNo],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<HullTreaty[]> {
    const { rows } = await this.pool.query<HullTreaty>(
      'SELECT treaty_no AS "treatyNo", hull_ref AS "hullRef", sum_insured AS "sumInsured", settlement_date AS "settlementDate" FROM qnm.hull_treaty WHERE port_of_loading = $1 ORDER BY hull_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<HullTreaty[]> {
    const { rows } = await this.pool.query<HullTreaty>(
      'SELECT treaty_no AS "treatyNo", hull_ref AS "hullRef", sum_insured AS "sumInsured", settlement_date AS "settlementDate" FROM qnm.hull_treaty WHERE sum_insured = $1 ORDER BY hull_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

}

/** Hull treaty extracts for the monthly bordereau. */
export function isHullTreatyWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull treaty flags for the quarter-end accrual. */
export function isHullTreatyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

