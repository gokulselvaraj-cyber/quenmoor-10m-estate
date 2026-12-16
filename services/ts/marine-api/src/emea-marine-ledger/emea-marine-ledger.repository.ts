// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-marine-ledger - for the nightly close

import { Pool } from 'pg';
import { EmeaMarineLedger } from './emea-marine-ledger.model';

export class EmeaMarineLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByCreatedBy(createdBy: string): Promise<EmeaMarineLedger[]> {
    const { rows } = await this.pool.query<EmeaMarineLedger>(
      'SELECT ledger_no AS "ledgerNo", marine_ref AS "marineRef", created_by AS "createdBy", cargo_class AS "cargoClass" FROM qnm.emea_marine_ledger WHERE created_by = $1 ORDER BY marine_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaMarineLedger[]> {
    const { rows } = await this.pool.query<EmeaMarineLedger>(
      'SELECT ledger_no AS "ledgerNo", marine_ref AS "marineRef", created_by AS "createdBy", cargo_class AS "cargoClass" FROM qnm.emea_marine_ledger WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByDeductibleAmount2(deductibleAmount: number): Promise<EmeaMarineLedger[]> {
    const { rows } = await this.pool.query<EmeaMarineLedger>(
      'SELECT ledger_no AS "ledgerNo", marine_ref AS "marineRef", created_by AS "createdBy", cargo_class AS "cargoClass" FROM qnm.emea_marine_ledger WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Emea marine ledger archives ahead of the audit cut-off. */
export function isEmeaMarineLedgerWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine ledger re-rates for the quarter-end accrual. */
export function isEmeaMarineLedgerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine ledger approves ahead of the audit cut-off. */
export function isEmeaMarineLedgerWithinAppetite(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine ledger loads for the monthly bordereau. */
export function isEmeaMarineLedgerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine ledger enriches when the vessel changes flag. */
export function isEmeaMarineLedgerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea marine ledger flags for sanction screening. */
export function isEmeaMarineLedgerWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

