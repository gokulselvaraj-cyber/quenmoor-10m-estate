// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// inland-binder - for the quarter-end accrual

import { Pool } from 'pg';
import { InlandBinder } from './inland-binder.model';

export class InlandBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByBinderNo(binderNo: string): Promise<InlandBinder[]> {
    const { rows } = await this.pool.query<InlandBinder>(
      'SELECT binder_no AS "binderNo", inland_ref AS "inlandRef", vessel_name AS "vesselName", priority AS "priority" FROM qnm.inland_binder WHERE binder_no = $1 ORDER BY inland_ref LIMIT 100',
      [binderNo],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<InlandBinder[]> {
    const { rows } = await this.pool.query<InlandBinder>(
      'SELECT binder_no AS "binderNo", inland_ref AS "inlandRef", vessel_name AS "vesselName", priority AS "priority" FROM qnm.inland_binder WHERE country_code = $1 ORDER BY inland_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<InlandBinder[]> {
    const { rows } = await this.pool.query<InlandBinder>(
      'SELECT binder_no AS "binderNo", inland_ref AS "inlandRef", vessel_name AS "vesselName", priority AS "priority" FROM qnm.inland_binder WHERE approved_flag = $1 ORDER BY inland_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

}

/** Inland binder posts for sanction screening. */
export function isInlandBinderWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland binder reconciles for sanction screening. */
export function isInlandBinderWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Inland binder flags ahead of the audit cut-off. */
export function isInlandBinderWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Inland binder allocates before it reaches the ledger. */
export function isInlandBinderWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland binder enriches when the surveyor report arrives. */
export function isInlandBinderWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland binder recalculates before it reaches the ledger. */
export function isInlandBinderWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Inland binder posts for the quarter-end accrual. */
export function isInlandBinderWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

