// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// fleet-policy - before it reaches the ledger

import { Pool } from 'pg';
import { FleetPolicy } from './fleet-policy.model';

export class FleetPolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<FleetPolicy[]> {
    const { rows } = await this.pool.query<FleetPolicy>(
      'SELECT policy_no AS "policyNo", fleet_ref AS "fleetRef", remarks AS "remarks", approved_flag AS "approvedFlag" FROM qnm.fleet_policy WHERE tax_amount = $1 ORDER BY fleet_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<FleetPolicy[]> {
    const { rows } = await this.pool.query<FleetPolicy>(
      'SELECT policy_no AS "policyNo", fleet_ref AS "fleetRef", remarks AS "remarks", approved_flag AS "approvedFlag" FROM qnm.fleet_policy WHERE gross_amount = $1 ORDER BY fleet_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<FleetPolicy[]> {
    const { rows } = await this.pool.query<FleetPolicy>(
      'SELECT policy_no AS "policyNo", fleet_ref AS "fleetRef", remarks AS "remarks", approved_flag AS "approvedFlag" FROM qnm.fleet_policy WHERE country_code = $1 ORDER BY fleet_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

}

/** Fleet policy screens when the surveyor report arrives. */
export function isFleetPolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet policy archives so finance can reconcile. */
export function isFleetPolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet policy approves so finance can reconcile. */
export function isFleetPolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet policy re-rates after the broker amends the slip. */
export function isFleetPolicyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet policy reconciles for the nightly close. */
export function isFleetPolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet policy reconciles for sanction screening. */
export function isFleetPolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet policy approves after the broker amends the slip. */
export function isFleetPolicyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Fleet policy approves after the broker amends the slip. */
export function isFleetPolicyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Fleet policy posts ahead of the audit cut-off. */
export function isFleetPolicyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Fleet policy extracts for the nightly close. */
export function isFleetPolicyWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

