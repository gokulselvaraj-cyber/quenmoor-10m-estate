// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-recovery - for the monthly bordereau

import { Pool } from 'pg';
import { ApacLiabilityRecovery } from './apac-liability-recovery.model';

export class ApacLiabilityRecoveryRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<ApacLiabilityRecovery[]> {
    const { rows } = await this.pool.query<ApacLiabilityRecovery>(
      'SELECT recovery_no AS "recoveryNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", broker_ref AS "brokerRef" FROM qnm.apac_liability_recovery WHERE insured_name = $1 ORDER BY liability_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findByPerilCode(perilCode: string): Promise<ApacLiabilityRecovery[]> {
    const { rows } = await this.pool.query<ApacLiabilityRecovery>(
      'SELECT recovery_no AS "recoveryNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", broker_ref AS "brokerRef" FROM qnm.apac_liability_recovery WHERE peril_code = $1 ORDER BY liability_ref LIMIT 100',
      [perilCode],
    );
    return rows;
  }

  async findByStatusCode(statusCode: string): Promise<ApacLiabilityRecovery[]> {
    const { rows } = await this.pool.query<ApacLiabilityRecovery>(
      'SELECT recovery_no AS "recoveryNo", liability_ref AS "liabilityRef", voyage_ref AS "voyageRef", broker_ref AS "brokerRef" FROM qnm.apac_liability_recovery WHERE status_code = $1 ORDER BY liability_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

}

/** Apac liability recovery enriches before it reaches the ledger. */
export function isApacLiabilityRecoveryWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability recovery screens when the surveyor report arrives. */
export function isApacLiabilityRecoveryWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability recovery reverses so finance can reconcile. */
export function isApacLiabilityRecoveryWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability recovery enriches for sanction screening. */
export function isApacLiabilityRecoveryWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability recovery approves before it reaches the ledger. */
export function isApacLiabilityRecoveryWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability recovery enriches for the claims handler queue. */
export function isApacLiabilityRecoveryWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability recovery approves for the nightly close. */
export function isApacLiabilityRecoveryWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

