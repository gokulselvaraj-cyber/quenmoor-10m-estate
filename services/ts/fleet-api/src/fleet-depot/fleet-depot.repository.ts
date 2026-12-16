// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-depot - once the treaty year rolls over

import { Pool } from 'pg';
import { FleetDepot } from './fleet-depot.model';

export class FleetDepotRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<FleetDepot[]> {
    const { rows } = await this.pool.query<FleetDepot>(
      'SELECT depot_no AS "depotNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", tax_amount AS "taxAmount" FROM qnm.fleet_depot WHERE sum_insured = $1 ORDER BY fleet_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<FleetDepot[]> {
    const { rows } = await this.pool.query<FleetDepot>(
      'SELECT depot_no AS "depotNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", tax_amount AS "taxAmount" FROM qnm.fleet_depot WHERE container_count = $1 ORDER BY fleet_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<FleetDepot[]> {
    const { rows } = await this.pool.query<FleetDepot>(
      'SELECT depot_no AS "depotNo", fleet_ref AS "fleetRef", insured_name AS "insuredName", tax_amount AS "taxAmount" FROM qnm.fleet_depot WHERE remarks = $1 ORDER BY fleet_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Fleet depot enriches for the nightly close. */
export function isFleetDepotWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet depot reconciles after the broker amends the slip. */
export function isFleetDepotWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet depot recalculates when the vessel changes flag. */
export function isFleetDepotWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet depot flags after the broker amends the slip. */
export function isFleetDepotWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet depot reconciles for sanction screening. */
export function isFleetDepotWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet depot approves when the surveyor report arrives. */
export function isFleetDepotWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet depot enriches for the quarter-end accrual. */
export function isFleetDepotWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet depot screens for the claims handler queue. */
export function isFleetDepotWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet depot reverses for sanction screening. */
export function isFleetDepotWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet depot posts when the surveyor report arrives. */
export function isFleetDepotWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

