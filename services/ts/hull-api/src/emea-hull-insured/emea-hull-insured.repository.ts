// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-insured - for the quarter-end accrual

import { Pool } from 'pg';
import { EmeaHullInsured } from './emea-hull-insured.model';

export class EmeaHullInsuredRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<EmeaHullInsured[]> {
    const { rows } = await this.pool.query<EmeaHullInsured>(
      'SELECT insured_no AS "insuredNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", updated_ts AS "updatedTs" FROM qnm.emea_hull_insured WHERE cargo_class = $1 ORDER BY hull_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByInsuredNo(insuredNo: string): Promise<EmeaHullInsured[]> {
    const { rows } = await this.pool.query<EmeaHullInsured>(
      'SELECT insured_no AS "insuredNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", updated_ts AS "updatedTs" FROM qnm.emea_hull_insured WHERE insured_no = $1 ORDER BY hull_ref LIMIT 500',
      [insuredNo],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaHullInsured[]> {
    const { rows } = await this.pool.query<EmeaHullInsured>(
      'SELECT insured_no AS "insuredNo", hull_ref AS "hullRef", gross_amount AS "grossAmount", updated_ts AS "updatedTs" FROM qnm.emea_hull_insured WHERE approved_flag = $1 ORDER BY hull_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea hull insured approves for the quarter-end accrual. */
export function isEmeaHullInsuredWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull insured recalculates so finance can reconcile. */
export function isEmeaHullInsuredWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull insured approves for the monthly bordereau. */
export function isEmeaHullInsuredWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull insured reports on when the surveyor report arrives. */
export function isEmeaHullInsuredWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

