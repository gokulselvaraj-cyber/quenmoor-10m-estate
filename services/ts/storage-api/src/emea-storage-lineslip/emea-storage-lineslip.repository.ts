// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-lineslip - for the nightly close

import { Pool } from 'pg';
import { EmeaStorageLineslip } from './emea-storage-lineslip.model';

export class EmeaStorageLineslipRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<EmeaStorageLineslip[]> {
    const { rows } = await this.pool.query<EmeaStorageLineslip>(
      'SELECT lineslip_no AS "lineslipNo", storage_ref AS "storageRef", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount" FROM qnm.emea_storage_lineslip WHERE expiry_date = $1 ORDER BY storage_ref LIMIT 100',
      [expiryDate],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<EmeaStorageLineslip[]> {
    const { rows } = await this.pool.query<EmeaStorageLineslip>(
      'SELECT lineslip_no AS "lineslipNo", storage_ref AS "storageRef", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount" FROM qnm.emea_storage_lineslip WHERE line_count = $1 ORDER BY storage_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByLineslipNo(lineslipNo: string): Promise<EmeaStorageLineslip[]> {
    const { rows } = await this.pool.query<EmeaStorageLineslip>(
      'SELECT lineslip_no AS "lineslipNo", storage_ref AS "storageRef", broker_ref AS "brokerRef", deductible_amount AS "deductibleAmount" FROM qnm.emea_storage_lineslip WHERE lineslip_no = $1 ORDER BY storage_ref LIMIT 500',
      [lineslipNo],
    );
    return rows;
  }

}

/** Emea storage lineslip reverses for the quarter-end accrual. */
export function isEmeaStorageLineslipWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage lineslip screens before it reaches the ledger. */
export function isEmeaStorageLineslipWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage lineslip recalculates before it reaches the ledger. */
export function isEmeaStorageLineslipWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage lineslip validates after the broker amends the slip. */
export function isEmeaStorageLineslipWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage lineslip approves after the broker amends the slip. */
export function isEmeaStorageLineslipWithinAuthority2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage lineslip re-rates for sanction screening. */
export function isEmeaStorageLineslipWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage lineslip allocates for the monthly bordereau. */
export function isEmeaStorageLineslipWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage lineslip reconciles when the surveyor report arrives. */
export function isEmeaStorageLineslipWithinAuthority3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

