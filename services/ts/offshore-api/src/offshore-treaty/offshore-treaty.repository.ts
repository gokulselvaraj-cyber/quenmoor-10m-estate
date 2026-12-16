// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-treaty - once the treaty year rolls over

import { Pool } from 'pg';
import { OffshoreTreaty } from './offshore-treaty.model';

export class OffshoreTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<OffshoreTreaty[]> {
    const { rows } = await this.pool.query<OffshoreTreaty>(
      'SELECT treaty_no AS "treatyNo", offshore_ref AS "offshoreRef", created_ts AS "createdTs", peril_code AS "perilCode" FROM qnm.offshore_treaty WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<OffshoreTreaty[]> {
    const { rows } = await this.pool.query<OffshoreTreaty>(
      'SELECT treaty_no AS "treatyNo", offshore_ref AS "offshoreRef", created_ts AS "createdTs", peril_code AS "perilCode" FROM qnm.offshore_treaty WHERE created_ts = $1 ORDER BY offshore_ref LIMIT 500',
      [createdTs],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<OffshoreTreaty[]> {
    const { rows } = await this.pool.query<OffshoreTreaty>(
      'SELECT treaty_no AS "treatyNo", offshore_ref AS "offshoreRef", created_ts AS "createdTs", peril_code AS "perilCode" FROM qnm.offshore_treaty WHERE created_by = $1 ORDER BY offshore_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Offshore treaty archives once the treaty year rolls over. */
export function isOffshoreTreatyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore treaty reconciles for the monthly bordereau. */
export function isOffshoreTreatyWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore treaty archives when the surveyor report arrives. */
export function isOffshoreTreatyWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore treaty flags ahead of the audit cut-off. */
export function isOffshoreTreatyWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore treaty loads when the surveyor report arrives. */
export function isOffshoreTreatyWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore treaty validates for the monthly bordereau. */
export function isOffshoreTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore treaty posts before it reaches the ledger. */
export function isOffshoreTreatyWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore treaty reverses when the vessel changes flag. */
export function isOffshoreTreatyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore treaty reconciles when the vessel changes flag. */
export function isOffshoreTreatyWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore treaty approves so finance can reconcile. */
export function isOffshoreTreatyWithinAuthority5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore treaty posts when the vessel changes flag. */
export function isOffshoreTreatyWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

