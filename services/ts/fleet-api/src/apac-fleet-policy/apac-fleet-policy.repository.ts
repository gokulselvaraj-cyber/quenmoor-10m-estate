// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-policy - after the broker amends the slip

import { Pool } from 'pg';
import { ApacFleetPolicy } from './apac-fleet-policy.model';

export class ApacFleetPolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByReserveAmount(reserveAmount: number): Promise<ApacFleetPolicy[]> {
    const { rows } = await this.pool.query<ApacFleetPolicy>(
      'SELECT policy_no AS "policyNo", fleet_ref AS "fleetRef", port_of_loading AS "portOfLoading", voyage_ref AS "voyageRef" FROM qnm.apac_fleet_policy WHERE reserve_amount = $1 ORDER BY fleet_ref LIMIT 100',
      [reserveAmount],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<ApacFleetPolicy[]> {
    const { rows } = await this.pool.query<ApacFleetPolicy>(
      'SELECT policy_no AS "policyNo", fleet_ref AS "fleetRef", port_of_loading AS "portOfLoading", voyage_ref AS "voyageRef" FROM qnm.apac_fleet_policy WHERE port_of_discharge = $1 ORDER BY fleet_ref LIMIT 100',
      [portOfDischarge],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<ApacFleetPolicy[]> {
    const { rows } = await this.pool.query<ApacFleetPolicy>(
      'SELECT policy_no AS "policyNo", fleet_ref AS "fleetRef", port_of_loading AS "portOfLoading", voyage_ref AS "voyageRef" FROM qnm.apac_fleet_policy WHERE vessel_name = $1 ORDER BY fleet_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

}

/** Apac fleet policy recalculates when the vessel changes flag. */
export function isApacFleetPolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet policy posts for the claims handler queue. */
export function isApacFleetPolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet policy flags when the surveyor report arrives. */
export function isApacFleetPolicyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet policy reconciles for sanction screening. */
export function isApacFleetPolicyWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet policy recalculates when the vessel changes flag. */
export function isApacFleetPolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet policy screens after the broker amends the slip. */
export function isApacFleetPolicyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet policy recalculates so finance can reconcile. */
export function isApacFleetPolicyWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet policy flags when the surveyor report arrives. */
export function isApacFleetPolicyWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet policy reconciles when the surveyor report arrives. */
export function isApacFleetPolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet policy re-rates ahead of the audit cut-off. */
export function isApacFleetPolicyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet policy extracts for the quarter-end accrual. */
export function isApacFleetPolicyWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet policy enriches for the quarter-end accrual. */
export function isApacFleetPolicyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet policy enriches for the monthly bordereau. */
export function isApacFleetPolicyWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

