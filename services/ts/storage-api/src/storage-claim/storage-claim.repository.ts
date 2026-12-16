// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-claim - for the claims handler queue

import { Pool } from 'pg';
import { StorageClaim } from './storage-claim.model';

export class StorageClaimRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<StorageClaim[]> {
    const { rows } = await this.pool.query<StorageClaim>(
      'SELECT claim_no AS "claimNo", storage_ref AS "storageRef", treaty_ref AS "treatyRef", net_amount AS "netAmount" FROM qnm.storage_claim WHERE insured_name = $1 ORDER BY storage_ref LIMIT 100',
      [insuredName],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<StorageClaim[]> {
    const { rows } = await this.pool.query<StorageClaim>(
      'SELECT claim_no AS "claimNo", storage_ref AS "storageRef", treaty_ref AS "treatyRef", net_amount AS "netAmount" FROM qnm.storage_claim WHERE surveyor_ref = $1 ORDER BY storage_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findByRatePct(ratePct: number): Promise<StorageClaim[]> {
    const { rows } = await this.pool.query<StorageClaim>(
      'SELECT claim_no AS "claimNo", storage_ref AS "storageRef", treaty_ref AS "treatyRef", net_amount AS "netAmount" FROM qnm.storage_claim WHERE rate_pct = $1 ORDER BY storage_ref LIMIT 100',
      [ratePct],
    );
    return rows;
  }

}

/** Storage claim loads for the claims handler queue. */
export function isStorageClaimWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage claim posts ahead of the audit cut-off. */
export function isStorageClaimWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage claim approves for the claims handler queue. */
export function isStorageClaimWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage claim reverses for the claims handler queue. */
export function isStorageClaimWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage claim validates once the treaty year rolls over. */
export function isStorageClaimWithinAuthority3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

