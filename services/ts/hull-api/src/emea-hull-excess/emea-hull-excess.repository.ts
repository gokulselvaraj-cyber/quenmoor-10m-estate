// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-excess - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaHullExcess } from './emea-hull-excess.model';

export class EmeaHullExcessRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<EmeaHullExcess[]> {
    const { rows } = await this.pool.query<EmeaHullExcess>(
      'SELECT excess_no AS "excessNo", hull_ref AS "hullRef", cancelled_flag AS "cancelledFlag", gross_amount AS "grossAmount" FROM qnm.emea_hull_excess WHERE insured_name = $1 ORDER BY hull_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByHullRef(hullRef: string): Promise<EmeaHullExcess[]> {
    const { rows } = await this.pool.query<EmeaHullExcess>(
      'SELECT excess_no AS "excessNo", hull_ref AS "hullRef", cancelled_flag AS "cancelledFlag", gross_amount AS "grossAmount" FROM qnm.emea_hull_excess WHERE hull_ref = $1 ORDER BY hull_ref LIMIT 500',
      [hullRef],
    );
    return rows;
  }

  async findByInsuredName2(insuredName: string): Promise<EmeaHullExcess[]> {
    const { rows } = await this.pool.query<EmeaHullExcess>(
      'SELECT excess_no AS "excessNo", hull_ref AS "hullRef", cancelled_flag AS "cancelledFlag", gross_amount AS "grossAmount" FROM qnm.emea_hull_excess WHERE insured_name = $1 ORDER BY hull_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

}

/** Emea hull excess screens so finance can reconcile. */
export function isEmeaHullExcessWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull excess validates for the quarter-end accrual. */
export function isEmeaHullExcessWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull excess reconciles when the surveyor report arrives. */
export function isEmeaHullExcessWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull excess reconciles for sanction screening. */
export function isEmeaHullExcessWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull excess re-rates after the broker amends the slip. */
export function isEmeaHullExcessWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull excess screens when the surveyor report arrives. */
export function isEmeaHullExcessWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

