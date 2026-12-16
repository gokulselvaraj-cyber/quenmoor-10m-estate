// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-referral - once the treaty year rolls over

import { Pool } from 'pg';
import { StorageReferral } from './storage-referral.model';

export class StorageReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findBySurveyorRef(surveyorRef: string): Promise<StorageReferral[]> {
    const { rows } = await this.pool.query<StorageReferral>(
      'SELECT referral_no AS "referralNo", storage_ref AS "storageRef", surveyor_ref AS "surveyorRef", insured_name AS "insuredName" FROM qnm.storage_referral WHERE surveyor_ref = $1 ORDER BY storage_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

  async findByPortOfDischarge(portOfDischarge: string): Promise<StorageReferral[]> {
    const { rows } = await this.pool.query<StorageReferral>(
      'SELECT referral_no AS "referralNo", storage_ref AS "storageRef", surveyor_ref AS "surveyorRef", insured_name AS "insuredName" FROM qnm.storage_referral WHERE port_of_discharge = $1 ORDER BY storage_ref LIMIT 500',
      [portOfDischarge],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<StorageReferral[]> {
    const { rows } = await this.pool.query<StorageReferral>(
      'SELECT referral_no AS "referralNo", storage_ref AS "storageRef", surveyor_ref AS "surveyorRef", insured_name AS "insuredName" FROM qnm.storage_referral WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

}

/** Storage referral screens for the quarter-end accrual. */
export function isStorageReferralWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage referral screens ahead of the audit cut-off. */
export function isStorageReferralWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage referral extracts for the claims handler queue. */
export function isStorageReferralWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage referral posts for the quarter-end accrual. */
export function isStorageReferralWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage referral re-rates ahead of the audit cut-off. */
export function isStorageReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

