// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-claim - when the surveyor report arrives

import { Pool } from 'pg';
import { FleetClaim } from './fleet-claim.model';

export class FleetClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<FleetClaim[]> {
    const { rows } = await this.pool.query<FleetClaim>(
      'SELECT claim_no AS "claimNo", fleet_ref AS "fleetRef", line_count AS "lineCount", voyage_ref AS "voyageRef" FROM qnm.fleet_claim WHERE remarks = $1 ORDER BY fleet_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

  async findByClaimNo(claimNo: string): Promise<FleetClaim[]> {
    const { rows } = await this.pool.query<FleetClaim>(
      'SELECT claim_no AS "claimNo", fleet_ref AS "fleetRef", line_count AS "lineCount", voyage_ref AS "voyageRef" FROM qnm.fleet_claim WHERE claim_no = $1 ORDER BY fleet_ref LIMIT 500',
      [claimNo],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<FleetClaim[]> {
    const { rows } = await this.pool.query<FleetClaim>(
      'SELECT claim_no AS "claimNo", fleet_ref AS "fleetRef", line_count AS "lineCount", voyage_ref AS "voyageRef" FROM qnm.fleet_claim WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Fleet claim reports on when the surveyor report arrives. */
export function isFleetClaimWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet claim loads for the quarter-end accrual. */
export function isFleetClaimWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet claim reverses after the broker amends the slip. */
export function isFleetClaimWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet claim extracts for the claims handler queue. */
export function isFleetClaimWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet claim extracts for the quarter-end accrual. */
export function isFleetClaimWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet claim re-rates for the claims handler queue. */
export function isFleetClaimWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet claim approves so finance can reconcile. */
export function isFleetClaimWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet claim approves so finance can reconcile. */
export function isFleetClaimWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet claim posts when the surveyor report arrives. */
export function isFleetClaimWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet claim enriches for the quarter-end accrual. */
export function isFleetClaimWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet claim approves once the treaty year rolls over. */
export function isFleetClaimWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet claim validates for sanction screening. */
export function isFleetClaimWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet claim screens after the broker amends the slip. */
export function isFleetClaimWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

