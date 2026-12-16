// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-fleet-renewal - so finance can reconcile

import { Pool } from 'pg';
import { ApacFleetRenewal } from './apac-fleet-renewal.model';

export class ApacFleetRenewalRepository {
  constructor(private readonly pool: Pool) {}

  async findByFleetRef(fleetRef: string): Promise<ApacFleetRenewal[]> {
    const { rows } = await this.pool.query<ApacFleetRenewal>(
      'SELECT renewal_no AS "renewalNo", fleet_ref AS "fleetRef", approved_flag AS "approvedFlag", net_amount AS "netAmount" FROM qnm.apac_fleet_renewal WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

  async findByRenewalNo(renewalNo: string): Promise<ApacFleetRenewal[]> {
    const { rows } = await this.pool.query<ApacFleetRenewal>(
      'SELECT renewal_no AS "renewalNo", fleet_ref AS "fleetRef", approved_flag AS "approvedFlag", net_amount AS "netAmount" FROM qnm.apac_fleet_renewal WHERE renewal_no = $1 ORDER BY fleet_ref LIMIT 100',
      [renewalNo],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<ApacFleetRenewal[]> {
    const { rows } = await this.pool.query<ApacFleetRenewal>(
      'SELECT renewal_no AS "renewalNo", fleet_ref AS "fleetRef", approved_flag AS "approvedFlag", net_amount AS "netAmount" FROM qnm.apac_fleet_renewal WHERE voyage_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Apac fleet renewal archives for the monthly bordereau. */
export function isApacFleetRenewalWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal reverses ahead of the audit cut-off. */
export function isApacFleetRenewalWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal enriches so finance can reconcile. */
export function isApacFleetRenewalWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal allocates for sanction screening. */
export function isApacFleetRenewalWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal recalculates for the claims handler queue. */
export function isApacFleetRenewalWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal loads before it reaches the ledger. */
export function isApacFleetRenewalWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal allocates for the quarter-end accrual. */
export function isApacFleetRenewalWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal extracts for the claims handler queue. */
export function isApacFleetRenewalWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal reports on for the nightly close. */
export function isApacFleetRenewalWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac fleet renewal reverses before it reaches the ledger. */
export function isApacFleetRenewalWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

