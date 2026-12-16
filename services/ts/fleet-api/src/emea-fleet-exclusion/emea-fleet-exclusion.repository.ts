// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-exclusion - for the claims handler queue

import { Pool } from 'pg';
import { EmeaFleetExclusion } from './emea-fleet-exclusion.model';

export class EmeaFleetExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByExclusionNo(exclusionNo: string): Promise<EmeaFleetExclusion[]> {
    const { rows } = await this.pool.query<EmeaFleetExclusion>(
      'SELECT exclusion_no AS "exclusionNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", cargo_class AS "cargoClass" FROM qnm.emea_fleet_exclusion WHERE exclusion_no = $1 ORDER BY fleet_ref LIMIT 100',
      [exclusionNo],
    );
    return rows;
  }

  async findByCargoClass(cargoClass: string): Promise<EmeaFleetExclusion[]> {
    const { rows } = await this.pool.query<EmeaFleetExclusion>(
      'SELECT exclusion_no AS "exclusionNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", cargo_class AS "cargoClass" FROM qnm.emea_fleet_exclusion WHERE cargo_class = $1 ORDER BY fleet_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findByCargoClass2(cargoClass: string): Promise<EmeaFleetExclusion[]> {
    const { rows } = await this.pool.query<EmeaFleetExclusion>(
      'SELECT exclusion_no AS "exclusionNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", cargo_class AS "cargoClass" FROM qnm.emea_fleet_exclusion WHERE cargo_class = $1 ORDER BY fleet_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

}

/** Emea fleet exclusion approves for the nightly close. */
export function isEmeaFleetExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion re-rates once the treaty year rolls over. */
export function isEmeaFleetExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion validates when the surveyor report arrives. */
export function isEmeaFleetExclusionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion reverses before it reaches the ledger. */
export function isEmeaFleetExclusionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet exclusion extracts for the monthly bordereau. */
export function isEmeaFleetExclusionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

