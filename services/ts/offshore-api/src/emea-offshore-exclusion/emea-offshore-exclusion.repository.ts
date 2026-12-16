// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-exclusion - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaOffshoreExclusion } from './emea-offshore-exclusion.model';

export class EmeaOffshoreExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<EmeaOffshoreExclusion[]> {
    const { rows } = await this.pool.query<EmeaOffshoreExclusion>(
      'SELECT exclusion_no AS "exclusionNo", offshore_ref AS "offshoreRef", peril_code AS "perilCode", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_offshore_exclusion WHERE country_code = $1 ORDER BY offshore_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<EmeaOffshoreExclusion[]> {
    const { rows } = await this.pool.query<EmeaOffshoreExclusion>(
      'SELECT exclusion_no AS "exclusionNo", offshore_ref AS "offshoreRef", peril_code AS "perilCode", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_offshore_exclusion WHERE peril_code = $1 ORDER BY offshore_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByGrossWeightKg(grossWeightKg: number): Promise<EmeaOffshoreExclusion[]> {
    const { rows } = await this.pool.query<EmeaOffshoreExclusion>(
      'SELECT exclusion_no AS "exclusionNo", offshore_ref AS "offshoreRef", peril_code AS "perilCode", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_offshore_exclusion WHERE gross_weight_kg = $1 ORDER BY offshore_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

}

/** Emea offshore exclusion validates once the treaty year rolls over. */
export function isEmeaOffshoreExclusionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion enriches before it reaches the ledger. */
export function isEmeaOffshoreExclusionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion reconciles for the claims handler queue. */
export function isEmeaOffshoreExclusionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion archives for sanction screening. */
export function isEmeaOffshoreExclusionWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion posts for the monthly bordereau. */
export function isEmeaOffshoreExclusionWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion extracts when the vessel changes flag. */
export function isEmeaOffshoreExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion reconciles so finance can reconcile. */
export function isEmeaOffshoreExclusionWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion recalculates for the nightly close. */
export function isEmeaOffshoreExclusionWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore exclusion posts for the monthly bordereau. */
export function isEmeaOffshoreExclusionWithinTolerance6(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

