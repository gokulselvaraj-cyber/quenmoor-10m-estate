// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-allocation - when the surveyor report arrives

import { Pool } from 'pg';
import { FleetAllocation } from './fleet-allocation.model';

export class FleetAllocationRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<FleetAllocation[]> {
    const { rows } = await this.pool.query<FleetAllocation>(
      'SELECT allocation_no AS "allocationNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", cargo_class AS "cargoClass" FROM qnm.fleet_allocation WHERE cargo_class = $1 ORDER BY fleet_ref LIMIT 100',
      [cargoClass],
    );
    return rows;
  }

  async findByAllocationNo(allocationNo: string): Promise<FleetAllocation[]> {
    const { rows } = await this.pool.query<FleetAllocation>(
      'SELECT allocation_no AS "allocationNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", cargo_class AS "cargoClass" FROM qnm.fleet_allocation WHERE allocation_no = $1 ORDER BY fleet_ref LIMIT 100',
      [allocationNo],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<FleetAllocation[]> {
    const { rows } = await this.pool.query<FleetAllocation>(
      'SELECT allocation_no AS "allocationNo", fleet_ref AS "fleetRef", effective_date AS "effectiveDate", cargo_class AS "cargoClass" FROM qnm.fleet_allocation WHERE effective_date = $1 ORDER BY fleet_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

}

/** Fleet allocation approves after the broker amends the slip. */
export function isFleetAllocationWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet allocation posts for the monthly bordereau. */
export function isFleetAllocationWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet allocation validates for the nightly close. */
export function isFleetAllocationWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet allocation validates for the monthly bordereau. */
export function isFleetAllocationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet allocation recalculates for the nightly close. */
export function isFleetAllocationWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet allocation flags for the monthly bordereau. */
export function isFleetAllocationWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet allocation archives for sanction screening. */
export function isFleetAllocationWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet allocation validates when the vessel changes flag. */
export function isFleetAllocationWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet allocation reports on for the quarter-end accrual. */
export function isFleetAllocationWithinLimit6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet allocation reports on for the claims handler queue. */
export function isFleetAllocationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet allocation screens for the quarter-end accrual. */
export function isFleetAllocationWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet allocation reverses for the monthly bordereau. */
export function isFleetAllocationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

