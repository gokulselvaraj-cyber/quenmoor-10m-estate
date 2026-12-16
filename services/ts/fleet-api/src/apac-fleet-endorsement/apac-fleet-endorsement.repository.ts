// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-endorsement - so finance can reconcile

import { Pool } from 'pg';
import { ApacFleetEndorsement } from './apac-fleet-endorsement.model';

export class ApacFleetEndorsementRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<ApacFleetEndorsement[]> {
    const { rows } = await this.pool.query<ApacFleetEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", fleet_ref AS "fleetRef", created_by AS "createdBy", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_fleet_endorsement WHERE cargo_class = $1 ORDER BY fleet_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacFleetEndorsement[]> {
    const { rows } = await this.pool.query<ApacFleetEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", fleet_ref AS "fleetRef", created_by AS "createdBy", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_fleet_endorsement WHERE created_by = $1 ORDER BY fleet_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<ApacFleetEndorsement[]> {
    const { rows } = await this.pool.query<ApacFleetEndorsement>(
      'SELECT endorsement_no AS "endorsementNo", fleet_ref AS "fleetRef", created_by AS "createdBy", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_fleet_endorsement WHERE expiry_date = $1 ORDER BY fleet_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Apac fleet endorsement validates for sanction screening. */
export function isApacFleetEndorsementWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet endorsement loads once the treaty year rolls over. */
export function isApacFleetEndorsementWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

