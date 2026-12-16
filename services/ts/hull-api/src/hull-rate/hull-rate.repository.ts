// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-rate - for the claims handler queue

import { Pool } from 'pg';
import { HullRate } from './hull-rate.model';

export class HullRateRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<HullRate[]> {
    const { rows } = await this.pool.query<HullRate>(
      'SELECT rate_no AS "rateNo", hull_ref AS "hullRef", treaty_ref AS "treatyRef", country_code AS "countryCode" FROM qnm.hull_rate WHERE gross_weight_kg = $1 ORDER BY hull_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByRateNo(rateNo: string): Promise<HullRate[]> {
    const { rows } = await this.pool.query<HullRate>(
      'SELECT rate_no AS "rateNo", hull_ref AS "hullRef", treaty_ref AS "treatyRef", country_code AS "countryCode" FROM qnm.hull_rate WHERE rate_no = $1 ORDER BY hull_ref LIMIT 500',
      [rateNo],
    );
    return rows;
  }

  async findByVesselName(vesselName: string): Promise<HullRate[]> {
    const { rows } = await this.pool.query<HullRate>(
      'SELECT rate_no AS "rateNo", hull_ref AS "hullRef", treaty_ref AS "treatyRef", country_code AS "countryCode" FROM qnm.hull_rate WHERE vessel_name = $1 ORDER BY hull_ref LIMIT 100',
      [vesselName],
    );
    return rows;
  }

}

/** Hull rate allocates for the claims handler queue. */
export function isHullRateWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull rate reconciles for the claims handler queue. */
export function isHullRateWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull rate flags for the claims handler queue. */
export function isHullRateWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull rate loads for sanction screening. */
export function isHullRateWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull rate extracts when the vessel changes flag. */
export function isHullRateWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull rate extracts for sanction screening. */
export function isHullRateWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull rate allocates once the treaty year rolls over. */
export function isHullRateWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull rate extracts when the surveyor report arrives. */
export function isHullRateWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull rate approves for the claims handler queue. */
export function isHullRateWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull rate allocates after the broker amends the slip. */
export function isHullRateWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull rate enriches for sanction screening. */
export function isHullRateWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

