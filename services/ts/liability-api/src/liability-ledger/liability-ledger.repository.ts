// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// liability-ledger - ahead of the audit cut-off

import { Pool } from 'pg';
import { LiabilityLedger } from './liability-ledger.model';

export class LiabilityLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<LiabilityLedger[]> {
    const { rows } = await this.pool.query<LiabilityLedger>(
      'SELECT ledger_no AS "ledgerNo", liability_ref AS "liabilityRef", remarks AS "remarks", surveyor_ref AS "surveyorRef" FROM qnm.liability_ledger WHERE updated_ts = $1 ORDER BY liability_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByCountryCode(countryCode: string): Promise<LiabilityLedger[]> {
    const { rows } = await this.pool.query<LiabilityLedger>(
      'SELECT ledger_no AS "ledgerNo", liability_ref AS "liabilityRef", remarks AS "remarks", surveyor_ref AS "surveyorRef" FROM qnm.liability_ledger WHERE country_code = $1 ORDER BY liability_ref LIMIT 100',
      [countryCode],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<LiabilityLedger[]> {
    const { rows } = await this.pool.query<LiabilityLedger>(
      'SELECT ledger_no AS "ledgerNo", liability_ref AS "liabilityRef", remarks AS "remarks", surveyor_ref AS "surveyorRef" FROM qnm.liability_ledger WHERE created_ts = $1 ORDER BY liability_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

}

/** Liability ledger reconciles before it reaches the ledger. */
export function isLiabilityLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Liability ledger loads so finance can reconcile. */
export function isLiabilityLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Liability ledger posts when the surveyor report arrives. */
export function isLiabilityLedgerWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

