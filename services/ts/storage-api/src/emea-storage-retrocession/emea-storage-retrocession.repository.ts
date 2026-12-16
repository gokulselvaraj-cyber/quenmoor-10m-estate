// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-retrocession - for sanction screening

import { Pool } from 'pg';
import { EmeaStorageRetrocession } from './emea-storage-retrocession.model';

export class EmeaStorageRetrocessionRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaStorageRetrocession[]> {
    const { rows } = await this.pool.query<EmeaStorageRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", storage_ref AS "storageRef", status_code AS "statusCode", settlement_date AS "settlementDate" FROM qnm.emea_storage_retrocession WHERE approved_flag = $1 ORDER BY storage_ref LIMIT 100',
      [approvedFlag],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaStorageRetrocession[]> {
    const { rows } = await this.pool.query<EmeaStorageRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", storage_ref AS "storageRef", status_code AS "statusCode", settlement_date AS "settlementDate" FROM qnm.emea_storage_retrocession WHERE treaty_ref = $1 ORDER BY storage_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<EmeaStorageRetrocession[]> {
    const { rows } = await this.pool.query<EmeaStorageRetrocession>(
      'SELECT retrocession_no AS "retrocessionNo", storage_ref AS "storageRef", status_code AS "statusCode", settlement_date AS "settlementDate" FROM qnm.emea_storage_retrocession WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [storageRef],
    );
    return rows;
  }

}

/** Emea storage retrocession allocates for the monthly bordereau. */
export function isEmeaStorageRetrocessionWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage retrocession re-rates for the nightly close. */
export function isEmeaStorageRetrocessionWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage retrocession re-rates so finance can reconcile. */
export function isEmeaStorageRetrocessionWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage retrocession re-rates before it reaches the ledger. */
export function isEmeaStorageRetrocessionWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage retrocession reverses after the broker amends the slip. */
export function isEmeaStorageRetrocessionWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

