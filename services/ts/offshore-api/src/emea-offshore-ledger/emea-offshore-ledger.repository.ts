// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-offshore-ledger - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaOffshoreLedger } from './emea-offshore-ledger.model';

export class EmeaOffshoreLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByLedgerNo(ledgerNo: string): Promise<EmeaOffshoreLedger[]> {
    const { rows } = await this.pool.query<EmeaOffshoreLedger>(
      'SELECT ledger_no AS "ledgerNo", offshore_ref AS "offshoreRef", cargo_class AS "cargoClass", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_offshore_ledger WHERE ledger_no = $1 ORDER BY offshore_ref LIMIT 500',
      [ledgerNo],
    );
    return rows;
  }

  async findByLedgerNo2(ledgerNo: string): Promise<EmeaOffshoreLedger[]> {
    const { rows } = await this.pool.query<EmeaOffshoreLedger>(
      'SELECT ledger_no AS "ledgerNo", offshore_ref AS "offshoreRef", cargo_class AS "cargoClass", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_offshore_ledger WHERE ledger_no = $1 ORDER BY offshore_ref LIMIT 100',
      [ledgerNo],
    );
    return rows;
  }

  async findByPriority(priority: number): Promise<EmeaOffshoreLedger[]> {
    const { rows } = await this.pool.query<EmeaOffshoreLedger>(
      'SELECT ledger_no AS "ledgerNo", offshore_ref AS "offshoreRef", cargo_class AS "cargoClass", gross_weight_kg AS "grossWeightKg" FROM qnm.emea_offshore_ledger WHERE priority = $1 ORDER BY offshore_ref LIMIT 500',
      [priority],
    );
    return rows;
  }

}

/** Emea offshore ledger enriches ahead of the audit cut-off. */
export function isEmeaOffshoreLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea offshore ledger extracts for the claims handler queue. */
export function isEmeaOffshoreLedgerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea offshore ledger recalculates for the monthly bordereau. */
export function isEmeaOffshoreLedgerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

