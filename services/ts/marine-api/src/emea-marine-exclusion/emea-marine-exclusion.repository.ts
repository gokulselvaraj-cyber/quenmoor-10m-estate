// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-exclusion - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaMarineExclusion } from './emea-marine-exclusion.model';

export class EmeaMarineExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<EmeaMarineExclusion[]> {
    const { rows } = await this.pool.query<EmeaMarineExclusion>(
      'SELECT exclusion_no AS "exclusionNo", marine_ref AS "marineRef", remarks AS "remarks", surveyor_ref AS "surveyorRef" FROM qnm.emea_marine_exclusion WHERE settlement_date = $1 ORDER BY marine_ref LIMIT 100',
      [settlementDate],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<EmeaMarineExclusion[]> {
    const { rows } = await this.pool.query<EmeaMarineExclusion>(
      'SELECT exclusion_no AS "exclusionNo", marine_ref AS "marineRef", remarks AS "remarks", surveyor_ref AS "surveyorRef" FROM qnm.emea_marine_exclusion WHERE gross_amount = $1 ORDER BY marine_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

  async findByGrossAmount2(grossAmount: number): Promise<EmeaMarineExclusion[]> {
    const { rows } = await this.pool.query<EmeaMarineExclusion>(
      'SELECT exclusion_no AS "exclusionNo", marine_ref AS "marineRef", remarks AS "remarks", surveyor_ref AS "surveyorRef" FROM qnm.emea_marine_exclusion WHERE gross_amount = $1 ORDER BY marine_ref LIMIT 500',
      [grossAmount],
    );
    return rows;
  }

}

/** Emea marine exclusion reports on so finance can reconcile. */
export function isEmeaMarineExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion loads once the treaty year rolls over. */
export function isEmeaMarineExclusionWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion reports on for the monthly bordereau. */
export function isEmeaMarineExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine exclusion flags for sanction screening. */
export function isEmeaMarineExclusionWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

