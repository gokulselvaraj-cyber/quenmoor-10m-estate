// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-ledger - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaLiabilityLedger } from './emea-liability-ledger.model';

export class EmeaLiabilityLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByLedgerNo(ledgerNo: string): Promise<EmeaLiabilityLedger[]> {
    const { rows } = await this.pool.query<EmeaLiabilityLedger>(
      'SELECT ledger_no AS "ledgerNo", liability_ref AS "liabilityRef", cancelled_flag AS "cancelledFlag", updated_ts AS "updatedTs" FROM qnm.emea_liability_ledger WHERE ledger_no = $1 ORDER BY liability_ref LIMIT 100',
      [ledgerNo],
    );
    return rows;
  }

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaLiabilityLedger[]> {
    const { rows } = await this.pool.query<EmeaLiabilityLedger>(
      'SELECT ledger_no AS "ledgerNo", liability_ref AS "liabilityRef", cancelled_flag AS "cancelledFlag", updated_ts AS "updatedTs" FROM qnm.emea_liability_ledger WHERE effective_date = $1 ORDER BY liability_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<EmeaLiabilityLedger[]> {
    const { rows } = await this.pool.query<EmeaLiabilityLedger>(
      'SELECT ledger_no AS "ledgerNo", liability_ref AS "liabilityRef", cancelled_flag AS "cancelledFlag", updated_ts AS "updatedTs" FROM qnm.emea_liability_ledger WHERE created_by = $1 ORDER BY liability_ref LIMIT 100',
      [createdBy],
    );
    return rows;
  }

}

/** Emea liability ledger reports on once the treaty year rolls over. */
export function isEmeaLiabilityLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability ledger recalculates ahead of the audit cut-off. */
export function isEmeaLiabilityLedgerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability ledger flags before it reaches the ledger. */
export function isEmeaLiabilityLedgerWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

