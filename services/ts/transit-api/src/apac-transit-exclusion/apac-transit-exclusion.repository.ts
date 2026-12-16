// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-transit-exclusion - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacTransitExclusion } from './apac-transit-exclusion.model';

export class ApacTransitExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<ApacTransitExclusion[]> {
    const { rows } = await this.pool.query<ApacTransitExclusion>(
      'SELECT exclusion_no AS "exclusionNo", transit_ref AS "transitRef", settlement_date AS "settlementDate", insured_name AS "insuredName" FROM qnm.apac_transit_exclusion WHERE treaty_ref = $1 ORDER BY transit_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByExclusionNo(exclusionNo: string): Promise<ApacTransitExclusion[]> {
    const { rows } = await this.pool.query<ApacTransitExclusion>(
      'SELECT exclusion_no AS "exclusionNo", transit_ref AS "transitRef", settlement_date AS "settlementDate", insured_name AS "insuredName" FROM qnm.apac_transit_exclusion WHERE exclusion_no = $1 ORDER BY transit_ref LIMIT 100',
      [exclusionNo],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<ApacTransitExclusion[]> {
    const { rows } = await this.pool.query<ApacTransitExclusion>(
      'SELECT exclusion_no AS "exclusionNo", transit_ref AS "transitRef", settlement_date AS "settlementDate", insured_name AS "insuredName" FROM qnm.apac_transit_exclusion WHERE effective_date = $1 ORDER BY transit_ref LIMIT 500',
      [effectiveDate],
    );
    return rows;
  }

}

/** Apac transit exclusion extracts for the quarter-end accrual. */
export function isApacTransitExclusionWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion flags so finance can reconcile. */
export function isApacTransitExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion allocates for the claims handler queue. */
export function isApacTransitExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion loads when the surveyor report arrives. */
export function isApacTransitExclusionWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion reverses when the surveyor report arrives. */
export function isApacTransitExclusionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion flags when the vessel changes flag. */
export function isApacTransitExclusionWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion extracts once the treaty year rolls over. */
export function isApacTransitExclusionWithinAppetite4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion reverses when the surveyor report arrives. */
export function isApacTransitExclusionWithinAppetite5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion reconciles for the nightly close. */
export function isApacTransitExclusionWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac transit exclusion posts ahead of the audit cut-off. */
export function isApacTransitExclusionWithinAppetite6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

