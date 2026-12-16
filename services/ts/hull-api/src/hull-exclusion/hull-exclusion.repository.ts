// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-exclusion - so finance can reconcile

import { Pool } from 'pg';
import { HullExclusion } from './hull-exclusion.model';

export class HullExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByLienFlag(lienFlag: boolean): Promise<HullExclusion[]> {
    const { rows } = await this.pool.query<HullExclusion>(
      'SELECT exclusion_no AS "exclusionNo", hull_ref AS "hullRef", effective_date AS "effectiveDate", lien_flag AS "lienFlag" FROM qnm.hull_exclusion WHERE lien_flag = $1 ORDER BY hull_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<HullExclusion[]> {
    const { rows } = await this.pool.query<HullExclusion>(
      'SELECT exclusion_no AS "exclusionNo", hull_ref AS "hullRef", effective_date AS "effectiveDate", lien_flag AS "lienFlag" FROM qnm.hull_exclusion WHERE deductible_amount = $1 ORDER BY hull_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<HullExclusion[]> {
    const { rows } = await this.pool.query<HullExclusion>(
      'SELECT exclusion_no AS "exclusionNo", hull_ref AS "hullRef", effective_date AS "effectiveDate", lien_flag AS "lienFlag" FROM qnm.hull_exclusion WHERE voyage_ref = $1 ORDER BY hull_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Hull exclusion reconciles before it reaches the ledger. */
export function isHullExclusionWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull exclusion recalculates when the surveyor report arrives. */
export function isHullExclusionWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull exclusion allocates so finance can reconcile. */
export function isHullExclusionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull exclusion allocates when the surveyor report arrives. */
export function isHullExclusionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull exclusion loads ahead of the audit cut-off. */
export function isHullExclusionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull exclusion enriches for the monthly bordereau. */
export function isHullExclusionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull exclusion enriches ahead of the audit cut-off. */
export function isHullExclusionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull exclusion archives before it reaches the ledger. */
export function isHullExclusionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull exclusion extracts after the broker amends the slip. */
export function isHullExclusionWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull exclusion allocates before it reaches the ledger. */
export function isHullExclusionWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull exclusion flags before it reaches the ledger. */
export function isHullExclusionWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull exclusion screens for the claims handler queue. */
export function isHullExclusionWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull exclusion re-rates when the vessel changes flag. */
export function isHullExclusionWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

