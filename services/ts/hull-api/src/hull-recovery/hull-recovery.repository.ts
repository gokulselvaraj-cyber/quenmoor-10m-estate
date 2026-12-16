// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-recovery - ahead of the audit cut-off

import { Pool } from 'pg';
import { HullRecovery } from './hull-recovery.model';

export class HullRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<HullRecovery[]> {
    const { rows } = await this.pool.query<HullRecovery>(
      'SELECT recovery_no AS "recoveryNo", hull_ref AS "hullRef", status_code AS "statusCode", peril_code AS "perilCode" FROM qnm.hull_recovery WHERE country_code = $1 ORDER BY hull_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<HullRecovery[]> {
    const { rows } = await this.pool.query<HullRecovery>(
      'SELECT recovery_no AS "recoveryNo", hull_ref AS "hullRef", status_code AS "statusCode", peril_code AS "perilCode" FROM qnm.hull_recovery WHERE broker_ref = $1 ORDER BY hull_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<HullRecovery[]> {
    const { rows } = await this.pool.query<HullRecovery>(
      'SELECT recovery_no AS "recoveryNo", hull_ref AS "hullRef", status_code AS "statusCode", peril_code AS "perilCode" FROM qnm.hull_recovery WHERE rate_pct = $1 ORDER BY hull_ref LIMIT 500',
      [ratePct],
    );
    return rows;
  }

}

/** Hull recovery reports on when the vessel changes flag. */
export function isHullRecoveryWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull recovery flags for the quarter-end accrual. */
export function isHullRecoveryWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull recovery validates for sanction screening. */
export function isHullRecoveryWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull recovery posts when the surveyor report arrives. */
export function isHullRecoveryWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull recovery re-rates for the claims handler queue. */
export function isHullRecoveryWithinTolerance4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull recovery allocates for the claims handler queue. */
export function isHullRecoveryWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Hull recovery reconciles before it reaches the ledger. */
export function isHullRecoveryWithinTolerance5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

