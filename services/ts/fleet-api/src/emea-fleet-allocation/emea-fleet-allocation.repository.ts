// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-allocation - for sanction screening

import { Pool } from 'pg';
import { EmeaFleetAllocation } from './emea-fleet-allocation.model';

export class EmeaFleetAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByFleetRef(fleetRef: string): Promise<EmeaFleetAllocation[]> {
    const { rows } = await this.pool.query<EmeaFleetAllocation>(
      'SELECT allocation_no AS "allocationNo", fleet_ref AS "fleetRef", created_by AS "createdBy", cargo_class AS "cargoClass" FROM qnm.emea_fleet_allocation WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

  async findByAllocationNo(allocationNo: string): Promise<EmeaFleetAllocation[]> {
    const { rows } = await this.pool.query<EmeaFleetAllocation>(
      'SELECT allocation_no AS "allocationNo", fleet_ref AS "fleetRef", created_by AS "createdBy", cargo_class AS "cargoClass" FROM qnm.emea_fleet_allocation WHERE allocation_no = $1 ORDER BY fleet_ref LIMIT 100',
      [allocationNo],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaFleetAllocation[]> {
    const { rows } = await this.pool.query<EmeaFleetAllocation>(
      'SELECT allocation_no AS "allocationNo", fleet_ref AS "fleetRef", created_by AS "createdBy", cargo_class AS "cargoClass" FROM qnm.emea_fleet_allocation WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea fleet allocation extracts ahead of the audit cut-off. */
export function isEmeaFleetAllocationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet allocation reconciles when the surveyor report arrives. */
export function isEmeaFleetAllocationWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

