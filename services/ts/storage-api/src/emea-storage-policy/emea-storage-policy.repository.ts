// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-policy - ahead of the audit cut-off

import { Pool } from 'pg';
import { EmeaStoragePolicy } from './emea-storage-policy.model';

export class EmeaStoragePolicyRepository {
  constructor(private readonly pool: Pool) {}

  async findByStorageRef(storageRef: string): Promise<EmeaStoragePolicy[]> {
    const { rows } = await this.pool.query<EmeaStoragePolicy>(
      'SELECT policy_no AS "policyNo", storage_ref AS "storageRef", treaty_ref AS "treatyRef", sum_insured AS "sumInsured" FROM qnm.emea_storage_policy WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaStoragePolicy[]> {
    const { rows } = await this.pool.query<EmeaStoragePolicy>(
      'SELECT policy_no AS "policyNo", storage_ref AS "storageRef", treaty_ref AS "treatyRef", sum_insured AS "sumInsured" FROM qnm.emea_storage_policy WHERE net_amount = $1 ORDER BY storage_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<EmeaStoragePolicy[]> {
    const { rows } = await this.pool.query<EmeaStoragePolicy>(
      'SELECT policy_no AS "policyNo", storage_ref AS "storageRef", treaty_ref AS "treatyRef", sum_insured AS "sumInsured" FROM qnm.emea_storage_policy WHERE contact_email = $1 ORDER BY storage_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Emea storage policy screens before it reaches the ledger. */
export function isEmeaStoragePolicyWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage policy reports on for the claims handler queue. */
export function isEmeaStoragePolicyWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage policy re-rates after the broker amends the slip. */
export function isEmeaStoragePolicyWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage policy reconciles so finance can reconcile. */
export function isEmeaStoragePolicyWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage policy reconciles for the quarter-end accrual. */
export function isEmeaStoragePolicyWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage policy screens so finance can reconcile. */
export function isEmeaStoragePolicyWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage policy flags for the claims handler queue. */
export function isEmeaStoragePolicyWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage policy loads for the nightly close. */
export function isEmeaStoragePolicyWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage policy flags after the broker amends the slip. */
export function isEmeaStoragePolicyWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage policy extracts for the nightly close. */
export function isEmeaStoragePolicyWithinLimit5(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

