// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-treaty - for the quarter-end accrual

import { Pool } from 'pg';
import { ReinsuranceTreaty } from './reinsurance-treaty.model';

export class ReinsuranceTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<ReinsuranceTreaty[]> {
    const { rows } = await this.pool.query<ReinsuranceTreaty>(
      'SELECT treaty_no AS "treatyNo", reinsurance_ref AS "reinsuranceRef", cargo_class AS "cargoClass", peril_code AS "perilCode" FROM qnm.reinsurance_treaty WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<ReinsuranceTreaty[]> {
    const { rows } = await this.pool.query<ReinsuranceTreaty>(
      'SELECT treaty_no AS "treatyNo", reinsurance_ref AS "reinsuranceRef", cargo_class AS "cargoClass", peril_code AS "perilCode" FROM qnm.reinsurance_treaty WHERE rate_pct = $1 ORDER BY reinsurance_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<ReinsuranceTreaty[]> {
    const { rows } = await this.pool.query<ReinsuranceTreaty>(
      'SELECT treaty_no AS "treatyNo", reinsurance_ref AS "reinsuranceRef", cargo_class AS "cargoClass", peril_code AS "perilCode" FROM qnm.reinsurance_treaty WHERE container_count = $1 ORDER BY reinsurance_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

}

/** Reinsurance treaty approves for the claims handler queue. */
export function isReinsuranceTreatyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance treaty approves after the broker amends the slip. */
export function isReinsuranceTreatyWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance treaty allocates ahead of the audit cut-off. */
export function isReinsuranceTreatyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance treaty screens so finance can reconcile. */
export function isReinsuranceTreatyWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance treaty extracts before it reaches the ledger. */
export function isReinsuranceTreatyWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance treaty allocates for the nightly close. */
export function isReinsuranceTreatyWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

