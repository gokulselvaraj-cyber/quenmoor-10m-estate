// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-accumulation - before it reaches the ledger

import { Pool } from 'pg';
import { ApacFleetAccumulation } from './apac-fleet-accumulation.model';

export class ApacFleetAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByContactEmail(contactEmail: string): Promise<ApacFleetAccumulation[]> {
    const { rows } = await this.pool.query<ApacFleetAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", contact_email AS "contactEmail" FROM qnm.apac_fleet_accumulation WHERE contact_email = $1 ORDER BY fleet_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<ApacFleetAccumulation[]> {
    const { rows } = await this.pool.query<ApacFleetAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", contact_email AS "contactEmail" FROM qnm.apac_fleet_accumulation WHERE created_ts = $1 ORDER BY fleet_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ApacFleetAccumulation[]> {
    const { rows } = await this.pool.query<ApacFleetAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", contact_email AS "contactEmail" FROM qnm.apac_fleet_accumulation WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

}

/** Apac fleet accumulation screens before it reaches the ledger. */
export function isApacFleetAccumulationWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet accumulation loads for the claims handler queue. */
export function isApacFleetAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet accumulation flags when the vessel changes flag. */
export function isApacFleetAccumulationWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet accumulation screens so finance can reconcile. */
export function isApacFleetAccumulationWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet accumulation archives ahead of the audit cut-off. */
export function isApacFleetAccumulationWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet accumulation screens for the nightly close. */
export function isApacFleetAccumulationWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

