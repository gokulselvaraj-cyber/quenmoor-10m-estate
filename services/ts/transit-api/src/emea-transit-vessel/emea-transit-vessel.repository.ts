// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-vessel - for the claims handler queue

import { Pool } from 'pg';
import { EmeaTransitVessel } from './emea-transit-vessel.model';

export class EmeaTransitVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<EmeaTransitVessel[]> {
    const { rows } = await this.pool.query<EmeaTransitVessel>(
      'SELECT vessel_no AS "vesselNo", transit_ref AS "transitRef", approved_flag AS "approvedFlag", updated_ts AS "updatedTs" FROM qnm.emea_transit_vessel WHERE rate_pct = $1 ORDER BY transit_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByUpdatedTs(updatedTs: string): Promise<EmeaTransitVessel[]> {
    const { rows } = await this.pool.query<EmeaTransitVessel>(
      'SELECT vessel_no AS "vesselNo", transit_ref AS "transitRef", approved_flag AS "approvedFlag", updated_ts AS "updatedTs" FROM qnm.emea_transit_vessel WHERE updated_ts = $1 ORDER BY transit_ref LIMIT 500',
      [updatedTs],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaTransitVessel[]> {
    const { rows } = await this.pool.query<EmeaTransitVessel>(
      'SELECT vessel_no AS "vesselNo", transit_ref AS "transitRef", approved_flag AS "approvedFlag", updated_ts AS "updatedTs" FROM qnm.emea_transit_vessel WHERE approved_flag = $1 ORDER BY transit_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Emea transit vessel reports on ahead of the audit cut-off. */
export function isEmeaTransitVesselWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit vessel approves for the nightly close. */
export function isEmeaTransitVesselWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit vessel archives ahead of the audit cut-off. */
export function isEmeaTransitVesselWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit vessel reconciles when the vessel changes flag. */
export function isEmeaTransitVesselWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit vessel screens once the treaty year rolls over. */
export function isEmeaTransitVesselWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit vessel recalculates for the claims handler queue. */
export function isEmeaTransitVesselWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit vessel allocates for sanction screening. */
export function isEmeaTransitVesselWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit vessel reverses when the surveyor report arrives. */
export function isEmeaTransitVesselWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit vessel reports on once the treaty year rolls over. */
export function isEmeaTransitVesselWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit vessel validates when the vessel changes flag. */
export function isEmeaTransitVesselWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

