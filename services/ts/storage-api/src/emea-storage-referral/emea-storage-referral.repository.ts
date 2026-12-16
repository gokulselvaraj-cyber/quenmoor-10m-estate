// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-referral - for sanction screening

import { Pool } from 'pg';
import { EmeaStorageReferral } from './emea-storage-referral.model';

export class EmeaStorageReferralRepository {
  constructor(private readonly pool: Pool) {}

  async findByPortOfLoading(portOfLoading: string): Promise<EmeaStorageReferral[]> {
    const { rows } = await this.pool.query<EmeaStorageReferral>(
      'SELECT referral_no AS "referralNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", port_of_discharge AS "portOfDischarge" FROM qnm.emea_storage_referral WHERE port_of_loading = $1 ORDER BY storage_ref LIMIT 500',
      [portOfLoading],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaStorageReferral[]> {
    const { rows } = await this.pool.query<EmeaStorageReferral>(
      'SELECT referral_no AS "referralNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", port_of_discharge AS "portOfDischarge" FROM qnm.emea_storage_referral WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<EmeaStorageReferral[]> {
    const { rows } = await this.pool.query<EmeaStorageReferral>(
      'SELECT referral_no AS "referralNo", storage_ref AS "storageRef", port_of_loading AS "portOfLoading", port_of_discharge AS "portOfDischarge" FROM qnm.emea_storage_referral WHERE sum_insured = $1 ORDER BY storage_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

}

/** Emea storage referral allocates before it reaches the ledger. */
export function isEmeaStorageReferralWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage referral recalculates for the claims handler queue. */
export function isEmeaStorageReferralWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage referral flags for the monthly bordereau. */
export function isEmeaStorageReferralWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage referral reconciles after the broker amends the slip. */
export function isEmeaStorageReferralWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage referral posts so finance can reconcile. */
export function isEmeaStorageReferralWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage referral enriches when the vessel changes flag. */
export function isEmeaStorageReferralWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage referral loads for the quarter-end accrual. */
export function isEmeaStorageReferralWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage referral reports on for the nightly close. */
export function isEmeaStorageReferralWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage referral flags once the treaty year rolls over. */
export function isEmeaStorageReferralWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage referral flags once the treaty year rolls over. */
export function isEmeaStorageReferralWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

