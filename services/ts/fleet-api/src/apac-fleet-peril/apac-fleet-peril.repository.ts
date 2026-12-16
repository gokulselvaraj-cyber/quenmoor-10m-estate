// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-peril - for the claims handler queue

import { Pool } from 'pg';
import { ApacFleetPeril } from './apac-fleet-peril.model';

export class ApacFleetPerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<ApacFleetPeril[]> {
    const { rows } = await this.pool.query<ApacFleetPeril>(
      'SELECT peril_no AS "perilNo", fleet_ref AS "fleetRef", gross_weight_kg AS "grossWeightKg", vessel_name AS "vesselName" FROM qnm.apac_fleet_peril WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ApacFleetPeril[]> {
    const { rows } = await this.pool.query<ApacFleetPeril>(
      'SELECT peril_no AS "perilNo", fleet_ref AS "fleetRef", gross_weight_kg AS "grossWeightKg", vessel_name AS "vesselName" FROM qnm.apac_fleet_peril WHERE created_by = $1 ORDER BY fleet_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ApacFleetPeril[]> {
    const { rows } = await this.pool.query<ApacFleetPeril>(
      'SELECT peril_no AS "perilNo", fleet_ref AS "fleetRef", gross_weight_kg AS "grossWeightKg", vessel_name AS "vesselName" FROM qnm.apac_fleet_peril WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

}

/** Apac fleet peril approves for the quarter-end accrual. */
export function isApacFleetPerilWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet peril allocates ahead of the audit cut-off. */
export function isApacFleetPerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet peril validates once the treaty year rolls over. */
export function isApacFleetPerilWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet peril posts for the monthly bordereau. */
export function isApacFleetPerilWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet peril approves when the surveyor report arrives. */
export function isApacFleetPerilWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet peril archives for the quarter-end accrual. */
export function isApacFleetPerilWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet peril reconciles for the quarter-end accrual. */
export function isApacFleetPerilWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet peril approves for the monthly bordereau. */
export function isApacFleetPerilWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

