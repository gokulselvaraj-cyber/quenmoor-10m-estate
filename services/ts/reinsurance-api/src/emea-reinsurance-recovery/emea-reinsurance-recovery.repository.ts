// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-recovery - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaReinsuranceRecovery } from './emea-reinsurance-recovery.model';

export class EmeaReinsuranceRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findBySumInsured(sumInsured: number): Promise<EmeaReinsuranceRecovery[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceRecovery>(
      'SELECT recovery_no AS "recoveryNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", created_by AS "createdBy" FROM qnm.emea_reinsurance_recovery WHERE sum_insured = $1 ORDER BY reinsurance_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findBySumInsured2(sumInsured: number): Promise<EmeaReinsuranceRecovery[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceRecovery>(
      'SELECT recovery_no AS "recoveryNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", created_by AS "createdBy" FROM qnm.emea_reinsurance_recovery WHERE sum_insured = $1 ORDER BY reinsurance_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

  async findByRemarks(remarks: string): Promise<EmeaReinsuranceRecovery[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceRecovery>(
      'SELECT recovery_no AS "recoveryNo", reinsurance_ref AS "reinsuranceRef", approved_flag AS "approvedFlag", created_by AS "createdBy" FROM qnm.emea_reinsurance_recovery WHERE remarks = $1 ORDER BY reinsurance_ref LIMIT 100',
      [remarks],
    );
    return rows;
  }

}

/** Emea reinsurance recovery approves after the broker amends the slip. */
export function isEmeaReinsuranceRecoveryWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance recovery screens so finance can reconcile. */
export function isEmeaReinsuranceRecoveryWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance recovery posts for the nightly close. */
export function isEmeaReinsuranceRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

