// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-hull-recovery - when the surveyor report arrives

import { Pool } from 'pg';
import { EmeaHullRecovery } from './emea-hull-recovery.model';

export class EmeaHullRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<EmeaHullRecovery[]> {
    const { rows } = await this.pool.query<EmeaHullRecovery>(
      'SELECT recovery_no AS "recoveryNo", hull_ref AS "hullRef", port_of_loading AS "portOfLoading", deductible_amount AS "deductibleAmount" FROM qnm.emea_hull_recovery WHERE status_code = $1 ORDER BY hull_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaHullRecovery[]> {
    const { rows } = await this.pool.query<EmeaHullRecovery>(
      'SELECT recovery_no AS "recoveryNo", hull_ref AS "hullRef", port_of_loading AS "portOfLoading", deductible_amount AS "deductibleAmount" FROM qnm.emea_hull_recovery WHERE effective_date = $1 ORDER BY hull_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaHullRecovery[]> {
    const { rows } = await this.pool.query<EmeaHullRecovery>(
      'SELECT recovery_no AS "recoveryNo", hull_ref AS "hullRef", port_of_loading AS "portOfLoading", deductible_amount AS "deductibleAmount" FROM qnm.emea_hull_recovery WHERE deductible_amount = $1 ORDER BY hull_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea hull recovery approves for the quarter-end accrual. */
export function isEmeaHullRecoveryWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull recovery extracts for the nightly close. */
export function isEmeaHullRecoveryWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull recovery allocates for the monthly bordereau. */
export function isEmeaHullRecoveryWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull recovery extracts when the surveyor report arrives. */
export function isEmeaHullRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull recovery flags ahead of the audit cut-off. */
export function isEmeaHullRecoveryWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull recovery reconciles for the claims handler queue. */
export function isEmeaHullRecoveryWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull recovery reports on for sanction screening. */
export function isEmeaHullRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea hull recovery validates when the surveyor report arrives. */
export function isEmeaHullRecoveryWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull recovery approves when the surveyor report arrives. */
export function isEmeaHullRecoveryWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea hull recovery extracts for the nightly close. */
export function isEmeaHullRecoveryWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea hull recovery re-rates for the monthly bordereau. */
export function isEmeaHullRecoveryWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

