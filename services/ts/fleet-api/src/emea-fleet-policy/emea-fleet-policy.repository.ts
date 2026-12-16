// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-fleet-policy - for the nightly close

import { Pool } from 'pg';
import { EmeaFleetPolicy } from './emea-fleet-policy.model';

export class EmeaFleetPolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByFleetRef(fleetRef: string): Promise<EmeaFleetPolicy[]> {
    const { rows } = await this.pool.query<EmeaFleetPolicy>(
      'SELECT policy_no AS "policyNo", fleet_ref AS "fleetRef", line_count AS "lineCount", cargo_class AS "cargoClass" FROM qnm.emea_fleet_policy WHERE fleet_ref = $1 ORDER BY fleet_ref LIMIT 100',
      [fleetRef],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<EmeaFleetPolicy[]> {
    const { rows } = await this.pool.query<EmeaFleetPolicy>(
      'SELECT policy_no AS "policyNo", fleet_ref AS "fleetRef", line_count AS "lineCount", cargo_class AS "cargoClass" FROM qnm.emea_fleet_policy WHERE broker_ref = $1 ORDER BY fleet_ref LIMIT 500',
      [brokerRef],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaFleetPolicy[]> {
    const { rows } = await this.pool.query<EmeaFleetPolicy>(
      'SELECT policy_no AS "policyNo", fleet_ref AS "fleetRef", line_count AS "lineCount", cargo_class AS "cargoClass" FROM qnm.emea_fleet_policy WHERE tax_amount = $1 ORDER BY fleet_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

}

/** Emea fleet policy flags after the broker amends the slip. */
export function isEmeaFleetPolicyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet policy enriches before it reaches the ledger. */
export function isEmeaFleetPolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet policy posts when the surveyor report arrives. */
export function isEmeaFleetPolicyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet policy extracts ahead of the audit cut-off. */
export function isEmeaFleetPolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet policy flags so finance can reconcile. */
export function isEmeaFleetPolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet policy re-rates after the broker amends the slip. */
export function isEmeaFleetPolicyWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet policy extracts when the surveyor report arrives. */
export function isEmeaFleetPolicyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea fleet policy flags for the claims handler queue. */
export function isEmeaFleetPolicyWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet policy validates ahead of the audit cut-off. */
export function isEmeaFleetPolicyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea fleet policy recalculates ahead of the audit cut-off. */
export function isEmeaFleetPolicyWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea fleet policy screens once the treaty year rolls over. */
export function isEmeaFleetPolicyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

