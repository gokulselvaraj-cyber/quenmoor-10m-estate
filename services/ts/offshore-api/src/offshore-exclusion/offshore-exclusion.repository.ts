// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-exclusion - for the monthly bordereau

import { Pool } from 'pg';
import { OffshoreExclusion } from './offshore-exclusion.model';

export class OffshoreExclusionRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<OffshoreExclusion[]> {
    const { rows } = await this.pool.query<OffshoreExclusion>(
      'SELECT exclusion_no AS "exclusionNo", offshore_ref AS "offshoreRef", created_by AS "createdBy", contact_email AS "contactEmail" FROM qnm.offshore_exclusion WHERE created_by = $1 ORDER BY offshore_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByOffshoreRef(offshoreRef: string): Promise<OffshoreExclusion[]> {
    const { rows } = await this.pool.query<OffshoreExclusion>(
      'SELECT exclusion_no AS "exclusionNo", offshore_ref AS "offshoreRef", created_by AS "createdBy", contact_email AS "contactEmail" FROM qnm.offshore_exclusion WHERE offshore_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [offshoreRef],
    );
    return rows;
  }

  async findByCreatedBy2(createdBy: string): Promise<OffshoreExclusion[]> {
    const { rows } = await this.pool.query<OffshoreExclusion>(
      'SELECT exclusion_no AS "exclusionNo", offshore_ref AS "offshoreRef", created_by AS "createdBy", contact_email AS "contactEmail" FROM qnm.offshore_exclusion WHERE created_by = $1 ORDER BY offshore_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

}

/** Offshore exclusion validates for the nightly close. */
export function isOffshoreExclusionWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore exclusion recalculates so finance can reconcile. */
export function isOffshoreExclusionWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore exclusion allocates after the broker amends the slip. */
export function isOffshoreExclusionWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore exclusion approves once the treaty year rolls over. */
export function isOffshoreExclusionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore exclusion validates when the surveyor report arrives. */
export function isOffshoreExclusionWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore exclusion allocates when the vessel changes flag. */
export function isOffshoreExclusionWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore exclusion recalculates for the nightly close. */
export function isOffshoreExclusionWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore exclusion extracts once the treaty year rolls over. */
export function isOffshoreExclusionWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore exclusion reports on when the vessel changes flag. */
export function isOffshoreExclusionWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore exclusion posts before it reaches the ledger. */
export function isOffshoreExclusionWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore exclusion loads once the treaty year rolls over. */
export function isOffshoreExclusionWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

