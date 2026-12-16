// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// storage-ledger - when the surveyor report arrives

import { Pool } from 'pg';
import { StorageLedger } from './storage-ledger.model';

export class StorageLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByExpiryDate(expiryDate: string): Promise<StorageLedger[]> {
    const { rows } = await this.pool.query<StorageLedger>(
      'SELECT ledger_no AS "ledgerNo", storage_ref AS "storageRef", expiry_date AS "expiryDate", approved_flag AS "approvedFlag" FROM qnm.storage_ledger WHERE expiry_date = $1 ORDER BY storage_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

  async findByLedgerNo(ledgerNo: string): Promise<StorageLedger[]> {
    const { rows } = await this.pool.query<StorageLedger>(
      'SELECT ledger_no AS "ledgerNo", storage_ref AS "storageRef", expiry_date AS "expiryDate", approved_flag AS "approvedFlag" FROM qnm.storage_ledger WHERE ledger_no = $1 ORDER BY storage_ref LIMIT 500',
      [ledgerNo],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<StorageLedger[]> {
    const { rows } = await this.pool.query<StorageLedger>(
      'SELECT ledger_no AS "ledgerNo", storage_ref AS "storageRef", expiry_date AS "expiryDate", approved_flag AS "approvedFlag" FROM qnm.storage_ledger WHERE port_of_loading = $1 ORDER BY storage_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

}

/** Storage ledger posts so finance can reconcile. */
export function isStorageLedgerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage ledger posts for the quarter-end accrual. */
export function isStorageLedgerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage ledger screens when the vessel changes flag. */
export function isStorageLedgerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Storage ledger allocates for the nightly close. */
export function isStorageLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage ledger validates for the nightly close. */
export function isStorageLedgerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Storage ledger reverses for the monthly bordereau. */
export function isStorageLedgerWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Storage ledger enriches before it reaches the ledger. */
export function isStorageLedgerWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

