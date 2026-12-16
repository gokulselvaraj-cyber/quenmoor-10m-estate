// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-policy - when the surveyor report arrives

import { Pool } from 'pg';
import { MarinePolicy } from './marine-policy.model';

export class MarinePolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByVoyageRef(voyageRef: string): Promise<MarinePolicy[]> {
    const { rows } = await this.pool.query<MarinePolicy>(
      'SELECT policy_no AS "policyNo", marine_ref AS "marineRef", insured_name AS "insuredName", vessel_name AS "vesselName" FROM qnm.marine_policy WHERE voyage_ref = $1 ORDER BY marine_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<MarinePolicy[]> {
    const { rows } = await this.pool.query<MarinePolicy>(
      'SELECT policy_no AS "policyNo", marine_ref AS "marineRef", insured_name AS "insuredName", vessel_name AS "vesselName" FROM qnm.marine_policy WHERE treaty_ref = $1 ORDER BY marine_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByVoyageRef2(voyageRef: string): Promise<MarinePolicy[]> {
    const { rows } = await this.pool.query<MarinePolicy>(
      'SELECT policy_no AS "policyNo", marine_ref AS "marineRef", insured_name AS "insuredName", vessel_name AS "vesselName" FROM qnm.marine_policy WHERE voyage_ref = $1 ORDER BY marine_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

}

/** Marine policy recalculates ahead of the audit cut-off. */
export function isMarinePolicyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine policy loads for the nightly close. */
export function isMarinePolicyWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine policy validates when the vessel changes flag. */
export function isMarinePolicyWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine policy flags once the treaty year rolls over. */
export function isMarinePolicyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

