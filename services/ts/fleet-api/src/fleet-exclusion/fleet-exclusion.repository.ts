// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-exclusion - for the monthly bordereau

import { Pool } from 'pg';
import { FleetExclusion } from './fleet-exclusion.model';

export class FleetExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByFleetRef(fleetRef: string): Promise<FleetExclusion[]> {
    const { rows } = await this.pool.query<FleetExclusion>(
      'SELECT exclusion_no AS "exclusionNo", fleet_ref AS "fleetRef", cancelled_flag AS "cancelledFlag", status_code AS "statusCode" FROM qnm.fleet_exclusion WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<FleetExclusion[]> {
    const { rows } = await this.pool.query<FleetExclusion>(
      'SELECT exclusion_no AS "exclusionNo", fleet_ref AS "fleetRef", cancelled_flag AS "cancelledFlag", status_code AS "statusCode" FROM qnm.fleet_exclusion WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 500',
      [vesselName],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<FleetExclusion[]> {
    const { rows } = await this.pool.query<FleetExclusion>(
      'SELECT exclusion_no AS "exclusionNo", fleet_ref AS "fleetRef", cancelled_flag AS "cancelledFlag", status_code AS "statusCode" FROM qnm.fleet_exclusion WHERE deductible_amount = $1 ORDER BY fleet_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Fleet exclusion reports on when the surveyor report arrives. */
export function isFleetExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet exclusion approves after the broker amends the slip. */
export function isFleetExclusionWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet exclusion recalculates for the quarter-end accrual. */
export function isFleetExclusionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet exclusion screens so finance can reconcile. */
export function isFleetExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet exclusion posts for sanction screening. */
export function isFleetExclusionWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet exclusion loads ahead of the audit cut-off. */
export function isFleetExclusionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet exclusion loads for the quarter-end accrual. */
export function isFleetExclusionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet exclusion loads for the quarter-end accrual. */
export function isFleetExclusionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

