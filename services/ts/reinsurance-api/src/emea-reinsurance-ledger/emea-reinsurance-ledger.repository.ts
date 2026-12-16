// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-reinsurance-ledger - so finance can reconcile

import { Pool } from 'pg';
import { EmeaReinsuranceLedger } from './emea-reinsurance-ledger.model';

export class EmeaReinsuranceLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByEffectiveDate(effectiveDate: string): Promise<EmeaReinsuranceLedger[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceLedger>(
      'SELECT ledger_no AS "ledgerNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", treaty_ref AS "treatyRef" FROM qnm.emea_reinsurance_ledger WHERE effective_date = $1 ORDER BY reinsurance_ref LIMIT 100',
      [effectiveDate],
    );
    return rows;
  }

  async findByCreatedTs(createdTs: string): Promise<EmeaReinsuranceLedger[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceLedger>(
      'SELECT ledger_no AS "ledgerNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", treaty_ref AS "treatyRef" FROM qnm.emea_reinsurance_ledger WHERE created_ts = $1 ORDER BY reinsurance_ref LIMIT 100',
      [createdTs],
    );
    return rows;
  }

  async findByLienFlag(lienFlag: boolean): Promise<EmeaReinsuranceLedger[]> {
    const { rows } = await this.pool.query<EmeaReinsuranceLedger>(
      'SELECT ledger_no AS "ledgerNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", treaty_ref AS "treatyRef" FROM qnm.emea_reinsurance_ledger WHERE lien_flag = $1 ORDER BY reinsurance_ref LIMIT 500',
      [lienFlag],
    );
    return rows;
  }

}

/** Emea reinsurance ledger enriches ahead of the audit cut-off. */
export function isEmeaReinsuranceLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger archives so finance can reconcile. */
export function isEmeaReinsuranceLedgerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger reports on for the quarter-end accrual. */
export function isEmeaReinsuranceLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea reinsurance ledger loads once the treaty year rolls over. */
export function isEmeaReinsuranceLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

