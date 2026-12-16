// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-storage-ledger - after the broker amends the slip

import { Pool } from 'pg';
import { ApacStorageLedger } from './apac-storage-ledger.model';

export class ApacStorageLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByStorageRef(storageRef: string): Promise<ApacStorageLedger[]> {
    const { rows } = await this.pool.query<ApacStorageLedger>(
      'SELECT ledger_no AS "ledgerNo", storage_ref AS "storageRef", settlement_date AS "settlementDate", rate_pct AS "ratePct" FROM qnm.apac_storage_ledger WHERE storage_ref = $1 ORDER BY storage_ref LIMIT 100',
      [storageRef],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacStorageLedger[]> {
    const { rows } = await this.pool.query<ApacStorageLedger>(
      'SELECT ledger_no AS "ledgerNo", storage_ref AS "storageRef", settlement_date AS "settlementDate", rate_pct AS "ratePct" FROM qnm.apac_storage_ledger WHERE deductible_amount = $1 ORDER BY storage_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByLedgerNo(ledgerNo: string): Promise<ApacStorageLedger[]> {
    const { rows } = await this.pool.query<ApacStorageLedger>(
      'SELECT ledger_no AS "ledgerNo", storage_ref AS "storageRef", settlement_date AS "settlementDate", rate_pct AS "ratePct" FROM qnm.apac_storage_ledger WHERE ledger_no = $1 ORDER BY storage_ref LIMIT 500',
      [ledgerNo],
    );
    return rows;
  }

}

/** Apac storage ledger loads before it reaches the ledger. */
export function isApacStorageLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac storage ledger reverses for the claims handler queue. */
export function isApacStorageLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac storage ledger re-rates after the broker amends the slip. */
export function isApacStorageLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

