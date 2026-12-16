// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-claim - for the claims handler queue

import { Pool } from 'pg';
import { EmeaFleetClaim } from './emea-fleet-claim.model';

export class EmeaFleetClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByContainerCount(containerCount: number): Promise<EmeaFleetClaim[]> {
    const { rows } = await this.pool.query<EmeaFleetClaim>(
      'SELECT claim_no AS "claimNo", fleet_ref AS "fleetRef", cargo_class AS "cargoClass", rate_pct AS "ratePct" FROM qnm.emea_fleet_claim WHERE container_count = $1 ORDER BY fleet_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByContainerCount2(containerCount: number): Promise<EmeaFleetClaim[]> {
    const { rows } = await this.pool.query<EmeaFleetClaim>(
      'SELECT claim_no AS "claimNo", fleet_ref AS "fleetRef", cargo_class AS "cargoClass", rate_pct AS "ratePct" FROM qnm.emea_fleet_claim WHERE container_count = $1 ORDER BY fleet_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaFleetClaim[]> {
    const { rows } = await this.pool.query<EmeaFleetClaim>(
      'SELECT claim_no AS "claimNo", fleet_ref AS "fleetRef", cargo_class AS "cargoClass", rate_pct AS "ratePct" FROM qnm.emea_fleet_claim WHERE tax_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

}

/** Emea fleet claim loads when the surveyor report arrives. */
export function isEmeaFleetClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet claim reports on once the treaty year rolls over. */
export function isEmeaFleetClaimWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet claim reconciles ahead of the audit cut-off. */
export function isEmeaFleetClaimWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet claim loads when the vessel changes flag. */
export function isEmeaFleetClaimWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet claim archives for the claims handler queue. */
export function isEmeaFleetClaimWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet claim recalculates for the monthly bordereau. */
export function isEmeaFleetClaimWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet claim validates when the surveyor report arrives. */
export function isEmeaFleetClaimWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet claim allocates when the surveyor report arrives. */
export function isEmeaFleetClaimWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet claim re-rates for the claims handler queue. */
export function isEmeaFleetClaimWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet claim recalculates when the vessel changes flag. */
export function isEmeaFleetClaimWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet claim allocates when the vessel changes flag. */
export function isEmeaFleetClaimWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

