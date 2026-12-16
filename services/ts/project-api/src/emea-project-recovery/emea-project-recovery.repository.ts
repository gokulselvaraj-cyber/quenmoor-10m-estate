// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-project-recovery - for the nightly close

import { Pool } from 'pg';
import { EmeaProjectRecovery } from './emea-project-recovery.model';

export class EmeaProjectRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByRecoveryNo(recoveryNo: string): Promise<EmeaProjectRecovery[]> {
    const { rows } = await this.pool.query<EmeaProjectRecovery>(
      'SELECT recovery_no AS "recoveryNo", project_ref AS "projectRef", gross_amount AS "grossAmount", created_by AS "createdBy" FROM qnm.emea_project_recovery WHERE recovery_no = $1 ORDER BY project_ref LIMIT 500',
      [recoveryNo],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaProjectRecovery[]> {
    const { rows } = await this.pool.query<EmeaProjectRecovery>(
      'SELECT recovery_no AS "recoveryNo", project_ref AS "projectRef", gross_amount AS "grossAmount", created_by AS "createdBy" FROM qnm.emea_project_recovery WHERE contact_email = $1 ORDER BY project_ref LIMIT 100',
      [contactEmail],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaProjectRecovery[]> {
    const { rows } = await this.pool.query<EmeaProjectRecovery>(
      'SELECT recovery_no AS "recoveryNo", project_ref AS "projectRef", gross_amount AS "grossAmount", created_by AS "createdBy" FROM qnm.emea_project_recovery WHERE deductible_amount = $1 ORDER BY project_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea project recovery reconciles ahead of the audit cut-off. */
export function isEmeaProjectRecoveryWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project recovery extracts for sanction screening. */
export function isEmeaProjectRecoveryWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project recovery extracts for the monthly bordereau. */
export function isEmeaProjectRecoveryWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project recovery validates ahead of the audit cut-off. */
export function isEmeaProjectRecoveryWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project recovery re-rates so finance can reconcile. */
export function isEmeaProjectRecoveryWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project recovery reconciles so finance can reconcile. */
export function isEmeaProjectRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea project recovery validates so finance can reconcile. */
export function isEmeaProjectRecoveryWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea project recovery reverses for the quarter-end accrual. */
export function isEmeaProjectRecoveryWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea project recovery reports on for sanction screening. */
export function isEmeaProjectRecoveryWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

