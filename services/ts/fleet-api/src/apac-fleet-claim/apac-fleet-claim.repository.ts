// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-claim - after the broker amends the slip

import { Pool } from 'pg';
import { ApacFleetClaim } from './apac-fleet-claim.model';

export class ApacFleetClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ApacFleetClaim[]> {
    const { rows } = await this.pool.query<ApacFleetClaim>(
      'SELECT claim_no AS "claimNo", fleet_ref AS "fleetRef", voyage_ref AS "voyageRef", status_code AS "statusCode" FROM qnm.apac_fleet_claim WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacFleetClaim[]> {
    const { rows } = await this.pool.query<ApacFleetClaim>(
      'SELECT claim_no AS "claimNo", fleet_ref AS "fleetRef", voyage_ref AS "voyageRef", status_code AS "statusCode" FROM qnm.apac_fleet_claim WHERE created_by = $1 ORDER BY fleet_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByQuantity(quantity: number): Promise<ApacFleetClaim[]> {
    const { rows } = await this.pool.query<ApacFleetClaim>(
      'SELECT claim_no AS "claimNo", fleet_ref AS "fleetRef", voyage_ref AS "voyageRef", status_code AS "statusCode" FROM qnm.apac_fleet_claim WHERE quantity = $1 ORDER BY fleet_ref LIMIT 100',
      [quantity],
    );
    return rows;
  }

}

/** Apac fleet claim allocates for the nightly close. */
export function isApacFleetClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet claim reverses before it reaches the ledger. */
export function isApacFleetClaimWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet claim approves when the vessel changes flag. */
export function isApacFleetClaimWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet claim approves for the nightly close. */
export function isApacFleetClaimWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet claim allocates for the monthly bordereau. */
export function isApacFleetClaimWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet claim allocates so finance can reconcile. */
export function isApacFleetClaimWithinLimit5(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet claim extracts for the monthly bordereau. */
export function isApacFleetClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet claim loads for the claims handler queue. */
export function isApacFleetClaimWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet claim extracts before it reaches the ledger. */
export function isApacFleetClaimWithinLimit6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet claim screens for the monthly bordereau. */
export function isApacFleetClaimWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet claim re-rates for the nightly close. */
export function isApacFleetClaimWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet claim extracts before it reaches the ledger. */
export function isApacFleetClaimWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet claim reports on before it reaches the ledger. */
export function isApacFleetClaimWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

