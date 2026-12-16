// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-recovery - for the claims handler queue

import { Pool } from 'pg';
import { ApacReinsuranceRecovery } from './apac-reinsurance-recovery.model';

export class ApacReinsuranceRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByTreatyRef(treatyRef: string): Promise<ApacReinsuranceRecovery[]> {
    const { rows } = await this.pool.query<ApacReinsuranceRecovery>(
      'SELECT recovery_no AS "recoveryNo", reinsurance_ref AS "reinsuranceRef", voyage_ref AS "voyageRef", quantity AS "quantity" FROM qnm.apac_reinsurance_recovery WHERE treaty_ref = $1 ORDER BY reinsurance_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ApacReinsuranceRecovery[]> {
    const { rows } = await this.pool.query<ApacReinsuranceRecovery>(
      'SELECT recovery_no AS "recoveryNo", reinsurance_ref AS "reinsuranceRef", voyage_ref AS "voyageRef", quantity AS "quantity" FROM qnm.apac_reinsurance_recovery WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ApacReinsuranceRecovery[]> {
    const { rows } = await this.pool.query<ApacReinsuranceRecovery>(
      'SELECT recovery_no AS "recoveryNo", reinsurance_ref AS "reinsuranceRef", voyage_ref AS "voyageRef", quantity AS "quantity" FROM qnm.apac_reinsurance_recovery WHERE sum_insured = $1 ORDER BY reinsurance_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

}

/** Apac reinsurance recovery reconciles for sanction screening. */
export function isApacReinsuranceRecoveryWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery reconciles for the monthly bordereau. */
export function isApacReinsuranceRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery reverses for the nightly close. */
export function isApacReinsuranceRecoveryWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery loads ahead of the audit cut-off. */
export function isApacReinsuranceRecoveryWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery allocates when the vessel changes flag. */
export function isApacReinsuranceRecoveryWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery reports on for the claims handler queue. */
export function isApacReinsuranceRecoveryWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery reports on for sanction screening. */
export function isApacReinsuranceRecoveryWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery reports on ahead of the audit cut-off. */
export function isApacReinsuranceRecoveryWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery archives for the quarter-end accrual. */
export function isApacReinsuranceRecoveryWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery allocates for the quarter-end accrual. */
export function isApacReinsuranceRecoveryWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery reports on after the broker amends the slip. */
export function isApacReinsuranceRecoveryWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance recovery reconciles for the claims handler queue. */
export function isApacReinsuranceRecoveryWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

