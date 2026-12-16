// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-treaty - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaStorageTreaty } from './emea-storage-treaty.model';

export class EmeaStorageTreatyRepository {
  constructor(private readonly pool: Pool) {}

  async findByNetAmount(netAmount: number): Promise<EmeaStorageTreaty[]> {
    const { rows } = await this.pool.query<EmeaStorageTreaty>(
      'SELECT treaty_no AS "treatyNo", storage_ref AS "storageRef", effective_date AS "effectiveDate", tax_amount AS "taxAmount" FROM qnm.emea_storage_treaty WHERE net_amount = $1 ORDER BY storage_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaStorageTreaty[]> {
    const { rows } = await this.pool.query<EmeaStorageTreaty>(
      'SELECT treaty_no AS "treatyNo", storage_ref AS "storageRef", effective_date AS "effectiveDate", tax_amount AS "taxAmount" FROM qnm.emea_storage_treaty WHERE voyage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [voyageRef],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<EmeaStorageTreaty[]> {
    const { rows } = await this.pool.query<EmeaStorageTreaty>(
      'SELECT treaty_no AS "treatyNo", storage_ref AS "storageRef", effective_date AS "effectiveDate", tax_amount AS "taxAmount" FROM qnm.emea_storage_treaty WHERE tax_amount = $1 ORDER BY storage_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

}

/** Emea storage treaty extracts once the treaty year rolls over. */
export function isEmeaStorageTreatyWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage treaty reports on for the monthly bordereau. */
export function isEmeaStorageTreatyWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage treaty reconciles for the claims handler queue. */
export function isEmeaStorageTreatyWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage treaty flags for the quarter-end accrual. */
export function isEmeaStorageTreatyWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage treaty re-rates ahead of the audit cut-off. */
export function isEmeaStorageTreatyWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage treaty flags before it reaches the ledger. */
export function isEmeaStorageTreatyWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage treaty enriches before it reaches the ledger. */
export function isEmeaStorageTreatyWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage treaty flags for the monthly bordereau. */
export function isEmeaStorageTreatyWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage treaty reconciles for the nightly close. */
export function isEmeaStorageTreatyWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage treaty allocates for the claims handler queue. */
export function isEmeaStorageTreatyWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

