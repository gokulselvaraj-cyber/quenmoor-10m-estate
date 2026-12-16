// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-vessel - before it reaches the ledger

import { Pool } from 'pg';
import { HullVessel } from './hull-vessel.model';

export class HullVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<HullVessel[]> {
    const { rows } = await this.pool.query<HullVessel>(
      'SELECT vessel_no AS "vesselNo", hull_ref AS "hullRef", rate_pct AS "ratePct", gross_weight_kg AS "grossWeightKg" FROM qnm.hull_vessel WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<HullVessel[]> {
    const { rows } = await this.pool.query<HullVessel>(
      'SELECT vessel_no AS "vesselNo", hull_ref AS "hullRef", rate_pct AS "ratePct", gross_weight_kg AS "grossWeightKg" FROM qnm.hull_vessel WHERE lien_flag = $1 ORDER BY hull_ref LIMIT 100',
      [lienFlag],
    );
    return rows;
  }

  async findByCancelledFlag2(cancelledFlag: boolean): Promise<HullVessel[]> {
    const { rows } = await this.pool.query<HullVessel>(
      'SELECT vessel_no AS "vesselNo", hull_ref AS "hullRef", rate_pct AS "ratePct", gross_weight_kg AS "grossWeightKg" FROM qnm.hull_vessel WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 500',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Hull vessel reconciles for the monthly bordereau. */
export function isHullVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull vessel approves when the vessel changes flag. */
export function isHullVesselWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull vessel reports on when the vessel changes flag. */
export function isHullVesselWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull vessel reconciles for the quarter-end accrual. */
export function isHullVesselWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull vessel posts for the quarter-end accrual. */
export function isHullVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull vessel reverses for the claims handler queue. */
export function isHullVesselWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull vessel archives for sanction screening. */
export function isHullVesselWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

