// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-referral - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacStorageReferral } from './apac-storage-referral.model';

export class ApacStorageReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<ApacStorageReferral[]> {
    const { rows } = await this.pool.query<ApacStorageReferral>(
      'SELECT referral_no AS "referralNo", storage_ref AS "storageRef", peril_code AS "perilCode", tax_amount AS "taxAmount" FROM qnm.apac_storage_referral WHERE status_code = $1 ORDER BY storage_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacStorageReferral[]> {
    const { rows } = await this.pool.query<ApacStorageReferral>(
      'SELECT referral_no AS "referralNo", storage_ref AS "storageRef", peril_code AS "perilCode", tax_amount AS "taxAmount" FROM qnm.apac_storage_referral WHERE broker_ref = $1 ORDER BY storage_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByBrokerRef2(brokerRef: string): Promise<ApacStorageReferral[]> {
    const { rows } = await this.pool.query<ApacStorageReferral>(
      'SELECT referral_no AS "referralNo", storage_ref AS "storageRef", peril_code AS "perilCode", tax_amount AS "taxAmount" FROM qnm.apac_storage_referral WHERE broker_ref = $1 ORDER BY storage_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Apac storage referral extracts after the broker amends the slip. */
export function isApacStorageReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage referral archives for the claims handler queue. */
export function isApacStorageReferralWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage referral extracts when the surveyor report arrives. */
export function isApacStorageReferralWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

