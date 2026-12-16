// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-peril - when the vessel changes flag

import { Pool } from 'pg';
import { EmeaStoragePeril } from './emea-storage-peril.model';

export class EmeaStoragePerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByStatusCode(statusCode: string): Promise<EmeaStoragePeril[]> {
    const { rows } = await this.pool.query<EmeaStoragePeril>(
      'SELECT peril_no AS "perilNo", storage_ref AS "storageRef", sum_insured AS "sumInsured", created_ts AS "createdTs" FROM qnm.emea_storage_peril WHERE status_code = $1 ORDER BY storage_ref LIMIT 500',
      [statusCode],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaStoragePeril[]> {
    const { rows } = await this.pool.query<EmeaStoragePeril>(
      'SELECT peril_no AS "perilNo", storage_ref AS "storageRef", sum_insured AS "sumInsured", created_ts AS "createdTs" FROM qnm.emea_storage_peril WHERE expiry_date = $1 ORDER BY storage_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<EmeaStoragePeril[]> {
    const { rows } = await this.pool.query<EmeaStoragePeril>(
      'SELECT peril_no AS "perilNo", storage_ref AS "storageRef", sum_insured AS "sumInsured", created_ts AS "createdTs" FROM qnm.emea_storage_peril WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

}

/** Emea storage peril validates ahead of the audit cut-off. */
export function isEmeaStoragePerilWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage peril approves when the surveyor report arrives. */
export function isEmeaStoragePerilWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage peril reports on for the quarter-end accrual. */
export function isEmeaStoragePerilWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage peril enriches after the broker amends the slip. */
export function isEmeaStoragePerilWithinLimit2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage peril reconciles before it reaches the ledger. */
export function isEmeaStoragePerilWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage peril extracts when the vessel changes flag. */
export function isEmeaStoragePerilWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage peril validates after the broker amends the slip. */
export function isEmeaStoragePerilWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage peril archives for the monthly bordereau. */
export function isEmeaStoragePerilWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage peril validates before it reaches the ledger. */
export function isEmeaStoragePerilWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage peril validates for the monthly bordereau. */
export function isEmeaStoragePerilWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage peril reconciles when the vessel changes flag. */
export function isEmeaStoragePerilWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage peril validates after the broker amends the slip. */
export function isEmeaStoragePerilWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage peril reverses for sanction screening. */
export function isEmeaStoragePerilWithinLimit4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

