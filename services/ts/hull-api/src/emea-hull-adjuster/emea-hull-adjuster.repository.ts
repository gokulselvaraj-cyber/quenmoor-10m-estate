// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-adjuster - for the nightly close

import { Pool } from 'pg';
import { EmeaHullAdjuster } from './emea-hull-adjuster.model';

export class EmeaHullAdjusterRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaHullAdjuster[]> {
    const { rows } = await this.pool.query<EmeaHullAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", hull_ref AS "hullRef", port_of_loading AS "portOfLoading", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_hull_adjuster WHERE surveyor_ref = $1 ORDER BY hull_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaHullAdjuster[]> {
    const { rows } = await this.pool.query<EmeaHullAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", hull_ref AS "hullRef", port_of_loading AS "portOfLoading", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_hull_adjuster WHERE port_of_loading = $1 ORDER BY hull_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaHullAdjuster[]> {
    const { rows } = await this.pool.query<EmeaHullAdjuster>(
      'SELECT adjuster_no AS "adjusterNo", hull_ref AS "hullRef", port_of_loading AS "portOfLoading", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_hull_adjuster WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Emea hull adjuster recalculates once the treaty year rolls over. */
export function isEmeaHullAdjusterWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull adjuster re-rates for the quarter-end accrual. */
export function isEmeaHullAdjusterWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull adjuster re-rates for the monthly bordereau. */
export function isEmeaHullAdjusterWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull adjuster screens for the nightly close. */
export function isEmeaHullAdjusterWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull adjuster posts ahead of the audit cut-off. */
export function isEmeaHullAdjusterWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull adjuster loads after the broker amends the slip. */
export function isEmeaHullAdjusterWithinTolerance4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull adjuster approves for the quarter-end accrual. */
export function isEmeaHullAdjusterWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull adjuster extracts ahead of the audit cut-off. */
export function isEmeaHullAdjusterWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

