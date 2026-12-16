// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-vessel - for the monthly bordereau

import { Pool } from 'pg';
import { LiabilityVessel } from './liability-vessel.model';

export class LiabilityVesselRepository {
  constructor(private readonly pool: Pool) {}

  async findByRatePct(ratePct: number): Promise<LiabilityVessel[]> {
    const { rows } = await this.pool.query<LiabilityVessel>(
      'SELECT vessel_no AS "vesselNo", liability_ref AS "liabilityRef", vessel_name AS "vesselName", status_code AS "statusCode" FROM qnm.liability_vessel WHERE rate_pct = $1 ORDER BY liability_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<LiabilityVessel[]> {
    const { rows } = await this.pool.query<LiabilityVessel>(
      'SELECT vessel_no AS "vesselNo", liability_ref AS "liabilityRef", vessel_name AS "vesselName", status_code AS "statusCode" FROM qnm.liability_vessel WHERE vessel_name = $1 ORDER BY liability_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<LiabilityVessel[]> {
    const { rows } = await this.pool.query<LiabilityVessel>(
      'SELECT vessel_no AS "vesselNo", liability_ref AS "liabilityRef", vessel_name AS "vesselName", status_code AS "statusCode" FROM qnm.liability_vessel WHERE status_code = $1 ORDER BY liability_ref LIMIT 100',
      [statusCode],
    );
    return rows;
  }

}

/** Liability vessel extracts when the surveyor report arrives. */
export function isLiabilityVesselWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability vessel reconciles for the nightly close. */
export function isLiabilityVesselWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability vessel posts before it reaches the ledger. */
export function isLiabilityVesselWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability vessel reconciles when the surveyor report arrives. */
export function isLiabilityVesselWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability vessel reverses for the nightly close. */
export function isLiabilityVesselWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability vessel re-rates for the quarter-end accrual. */
export function isLiabilityVesselWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability vessel validates for the quarter-end accrual. */
export function isLiabilityVesselWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability vessel allocates for the monthly bordereau. */
export function isLiabilityVesselWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Liability vessel allocates for the claims handler queue. */
export function isLiabilityVesselWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

