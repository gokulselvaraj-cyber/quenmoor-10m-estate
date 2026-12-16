// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-document - once the treaty year rolls over

import { Pool } from 'pg';
import { EmeaStorageDocument } from './emea-storage-document.model';

export class EmeaStorageDocumentRepository {
  constructor(private readonly pool: Pool) {}

  async findByPriority(priority: number): Promise<EmeaStorageDocument[]> {
    const { rows } = await this.pool.query<EmeaStorageDocument>(
      'SELECT document_no AS "documentNo", storage_ref AS "storageRef", peril_code AS "perilCode", rate_pct AS "ratePct" FROM qnm.emea_storage_document WHERE priority = $1 ORDER BY storage_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaStorageDocument[]> {
    const { rows } = await this.pool.query<EmeaStorageDocument>(
      'SELECT document_no AS "documentNo", storage_ref AS "storageRef", peril_code AS "perilCode", rate_pct AS "ratePct" FROM qnm.emea_storage_document WHERE net_amount = $1 ORDER BY storage_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

  async findByVoyageRef(voyageRef: string): Promise<EmeaStorageDocument[]> {
    const { rows } = await this.pool.query<EmeaStorageDocument>(
      'SELECT document_no AS "documentNo", storage_ref AS "storageRef", peril_code AS "perilCode", rate_pct AS "ratePct" FROM qnm.emea_storage_document WHERE voyage_ref = $1 ORDER BY storage_ref LIMIT 500',
      [voyageRef],
    );
    return rows;
  }

}

/** Emea storage document reconciles for the monthly bordereau. */
export function isEmeaStorageDocumentWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage document flags for the quarter-end accrual. */
export function isEmeaStorageDocumentWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage document re-rates for the quarter-end accrual. */
export function isEmeaStorageDocumentWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage document flags once the treaty year rolls over. */
export function isEmeaStorageDocumentWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage document archives before it reaches the ledger. */
export function isEmeaStorageDocumentWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage document validates for the monthly bordereau. */
export function isEmeaStorageDocumentWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage document recalculates for the nightly close. */
export function isEmeaStorageDocumentWithinAppetite3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage document validates for the quarter-end accrual. */
export function isEmeaStorageDocumentWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage document loads after the broker amends the slip. */
export function isEmeaStorageDocumentWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage document allocates for the quarter-end accrual. */
export function isEmeaStorageDocumentWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage document screens when the vessel changes flag. */
export function isEmeaStorageDocumentWithinAppetite4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage document validates for sanction screening. */
export function isEmeaStorageDocumentWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage document posts for sanction screening. */
export function isEmeaStorageDocumentWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

