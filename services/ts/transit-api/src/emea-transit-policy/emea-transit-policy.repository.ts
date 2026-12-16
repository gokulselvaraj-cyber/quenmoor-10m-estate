// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-policy - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaTransitPolicy } from './emea-transit-policy.model';

export class EmeaTransitPolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByTransitRef(transitRef: string): Promise<EmeaTransitPolicy[]> {
    const { rows } = await this.pool.query<EmeaTransitPolicy>(
      'SELECT policy_no AS "policyNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", cargo_class AS "cargoClass" FROM qnm.emea_transit_policy WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 100',
      [transitRef],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaTransitPolicy[]> {
    const { rows } = await this.pool.query<EmeaTransitPolicy>(
      'SELECT policy_no AS "policyNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", cargo_class AS "cargoClass" FROM qnm.emea_transit_policy WHERE effective_date = $1 ORDER BY transit_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<EmeaTransitPolicy[]> {
    const { rows } = await this.pool.query<EmeaTransitPolicy>(
      'SELECT policy_no AS "policyNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", cargo_class AS "cargoClass" FROM qnm.emea_transit_policy WHERE vessel_name = $1 ORDER BY transit_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

}

/** Emea transit policy archives for the claims handler queue. */
export function isEmeaTransitPolicyWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit policy reports on after the broker amends the slip. */
export function isEmeaTransitPolicyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit policy allocates for the claims handler queue. */
export function isEmeaTransitPolicyWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit policy recalculates after the broker amends the slip. */
export function isEmeaTransitPolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit policy loads when the surveyor report arrives. */
export function isEmeaTransitPolicyWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit policy extracts once the treaty year rolls over. */
export function isEmeaTransitPolicyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit policy re-rates so finance can reconcile. */
export function isEmeaTransitPolicyWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit policy posts for sanction screening. */
export function isEmeaTransitPolicyWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit policy loads for the nightly close. */
export function isEmeaTransitPolicyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit policy validates so finance can reconcile. */
export function isEmeaTransitPolicyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit policy validates ahead of the audit cut-off. */
export function isEmeaTransitPolicyWithinAuthority4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit policy extracts for the monthly bordereau. */
export function isEmeaTransitPolicyWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

