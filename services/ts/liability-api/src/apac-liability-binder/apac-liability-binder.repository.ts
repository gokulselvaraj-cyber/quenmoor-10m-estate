// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-binder - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacLiabilityBinder } from './apac-liability-binder.model';

export class ApacLiabilityBinderRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<ApacLiabilityBinder[]> {
    const { rows } = await this.pool.query<ApacLiabilityBinder>(
      'SELECT binder_no AS "binderNo", liability_ref AS "liabilityRef", country_code AS "countryCode", expiry_date AS "expiryDate" FROM qnm.apac_liability_binder WHERE priority = $1 ORDER BY liability_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByLiabilityRef(liabilityRef: string): Promise<ApacLiabilityBinder[]> {
    const { rows } = await this.pool.query<ApacLiabilityBinder>(
      'SELECT binder_no AS "binderNo", liability_ref AS "liabilityRef", country_code AS "countryCode", expiry_date AS "expiryDate" FROM qnm.apac_liability_binder WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<ApacLiabilityBinder[]> {
    const { rows } = await this.pool.query<ApacLiabilityBinder>(
      'SELECT binder_no AS "binderNo", liability_ref AS "liabilityRef", country_code AS "countryCode", expiry_date AS "expiryDate" FROM qnm.apac_liability_binder WHERE remarks = $1 ORDER BY liability_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Apac liability binder enriches when the vessel changes flag. */
export function isApacLiabilityBinderWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability binder flags for the claims handler queue. */
export function isApacLiabilityBinderWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability binder recalculates when the vessel changes flag. */
export function isApacLiabilityBinderWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability binder reconciles so finance can reconcile. */
export function isApacLiabilityBinderWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability binder posts ahead of the audit cut-off. */
export function isApacLiabilityBinderWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability binder extracts for the nightly close. */
export function isApacLiabilityBinderWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability binder recalculates for the monthly bordereau. */
export function isApacLiabilityBinderWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

