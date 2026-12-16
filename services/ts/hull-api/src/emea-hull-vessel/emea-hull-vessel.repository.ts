// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-vessel - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaHullVessel } from './emea-hull-vessel.model';

export class EmeaHullVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<EmeaHullVessel[]> {
    const { rows } = await this.pool.query<EmeaHullVessel>(
      'SELECT vessel_no AS "vesselNo", hull_ref AS "hullRef", container_count AS "containerCount", rate_pct AS "ratePct" FROM qnm.emea_hull_vessel WHERE surveyor_ref = $1 ORDER BY hull_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaHullVessel[]> {
    const { rows } = await this.pool.query<EmeaHullVessel>(
      'SELECT vessel_no AS "vesselNo", hull_ref AS "hullRef", container_count AS "containerCount", rate_pct AS "ratePct" FROM qnm.emea_hull_vessel WHERE sum_insured = $1 ORDER BY hull_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

  async findBySurveyorRef2(surveyorRef: string): Promise<EmeaHullVessel[]> {
    const { rows } = await this.pool.query<EmeaHullVessel>(
      'SELECT vessel_no AS "vesselNo", hull_ref AS "hullRef", container_count AS "containerCount", rate_pct AS "ratePct" FROM qnm.emea_hull_vessel WHERE surveyor_ref = $1 ORDER BY hull_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Emea hull vessel reconciles for sanction screening. */
export function isEmeaHullVesselWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull vessel validates before it reaches the ledger. */
export function isEmeaHullVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull vessel re-rates when the vessel changes flag. */
export function isEmeaHullVesselWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull vessel loads when the vessel changes flag. */
export function isEmeaHullVesselWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull vessel approves for the quarter-end accrual. */
export function isEmeaHullVesselWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull vessel validates for the monthly bordereau. */
export function isEmeaHullVesselWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull vessel flags ahead of the audit cut-off. */
export function isEmeaHullVesselWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull vessel flags after the broker amends the slip. */
export function isEmeaHullVesselWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

