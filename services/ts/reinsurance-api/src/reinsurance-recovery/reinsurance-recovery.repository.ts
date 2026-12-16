// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-recovery - after the broker amends the slip

import { Pool } from 'pg';
import { ReinsuranceRecovery } from './reinsurance-recovery.model';

export class ReinsuranceRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByLineCount(lineCount: number): Promise<ReinsuranceRecovery[]> {
    const { rows } = await this.pool.query<ReinsuranceRecovery>(
      'SELECT recovery_no AS "recoveryNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", priority AS "priority" FROM qnm.reinsurance_recovery WHERE line_count = $1 ORDER BY reinsurance_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByLineCount2(lineCount: number): Promise<ReinsuranceRecovery[]> {
    const { rows } = await this.pool.query<ReinsuranceRecovery>(
      'SELECT recovery_no AS "recoveryNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", priority AS "priority" FROM qnm.reinsurance_recovery WHERE line_count = $1 ORDER BY reinsurance_ref LIMIT 500',
      [lineCount],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<ReinsuranceRecovery[]> {
    const { rows } = await this.pool.query<ReinsuranceRecovery>(
      'SELECT recovery_no AS "recoveryNo", reinsurance_ref AS "reinsuranceRef", expiry_date AS "expiryDate", priority AS "priority" FROM qnm.reinsurance_recovery WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Reinsurance recovery loads for the quarter-end accrual. */
export function isReinsuranceRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery reports on so finance can reconcile. */
export function isReinsuranceRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery flags so finance can reconcile. */
export function isReinsuranceRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery archives when the surveyor report arrives. */
export function isReinsuranceRecoveryWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery re-rates for the claims handler queue. */
export function isReinsuranceRecoveryWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery validates when the surveyor report arrives. */
export function isReinsuranceRecoveryWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance recovery enriches for sanction screening. */
export function isReinsuranceRecoveryWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

