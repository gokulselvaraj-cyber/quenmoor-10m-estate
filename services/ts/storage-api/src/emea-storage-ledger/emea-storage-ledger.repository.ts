// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-storage-ledger - for the monthly bordereau

import { Pool } from 'pg';
import { EmeaStorageLedger } from './emea-storage-ledger.model';

export class EmeaStorageLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByCountryCode(countryCode: string): Promise<EmeaStorageLedger[]> {
    const { rows } = await this.pool.query<EmeaStorageLedger>(
      'SELECT ledger_no AS "ledgerNo", storage_ref AS "storageRef", approved_flag AS "approvedFlag", voyage_ref AS "voyageRef" FROM qnm.emea_storage_ledger WHERE country_code = $1 ORDER BY storage_ref LIMIT 500',
      [countryCode],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<EmeaStorageLedger[]> {
    const { rows } = await this.pool.query<EmeaStorageLedger>(
      'SELECT ledger_no AS "ledgerNo", storage_ref AS "storageRef", approved_flag AS "approvedFlag", voyage_ref AS "voyageRef" FROM qnm.emea_storage_ledger WHERE container_count = $1 ORDER BY storage_ref LIMIT 100',
      [containerCount],
    );
    return rows;
  }

  async findByStorageRef(storageRef: string): Promise<EmeaStorageLedger[]> {
    const { rows } = await this.pool.query<EmeaStorageLedger>(
      'SELECT ledger_no AS "ledgerNo", storage_ref AS "storageRef", approved_flag AS "approvedFlag", voyage_ref AS "voyageRef" FROM qnm.emea_storage_ledger WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

}

/** Emea storage ledger flags for the quarter-end accrual. */
export function isEmeaStorageLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage ledger validates so finance can reconcile. */
export function isEmeaStorageLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage ledger approves for the monthly bordereau. */
export function isEmeaStorageLedgerWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage ledger reports on after the broker amends the slip. */
export function isEmeaStorageLedgerWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea storage ledger screens for the claims handler queue. */
export function isEmeaStorageLedgerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage ledger approves ahead of the audit cut-off. */
export function isEmeaStorageLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea storage ledger re-rates for the nightly close. */
export function isEmeaStorageLedgerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea storage ledger re-rates for the nightly close. */
export function isEmeaStorageLedgerWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

