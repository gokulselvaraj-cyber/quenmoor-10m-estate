// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// marine-ledger - so finance can reconcile

import { Pool } from 'pg';
import { MarineLedger } from './marine-ledger.model';

export class MarineLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByBrokerRef(brokerRef: string): Promise<MarineLedger[]> {
    const { rows } = await this.pool.query<MarineLedger>(
      'SELECT ledger_no AS "ledgerNo", marine_ref AS "marineRef", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg" FROM qnm.marine_ledger WHERE broker_ref = $1 ORDER BY marine_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByLedgerNo(ledgerNo: string): Promise<MarineLedger[]> {
    const { rows } = await this.pool.query<MarineLedger>(
      'SELECT ledger_no AS "ledgerNo", marine_ref AS "marineRef", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg" FROM qnm.marine_ledger WHERE ledger_no = $1 ORDER BY marine_ref LIMIT 500',
      [ledgerNo],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<MarineLedger[]> {
    const { rows } = await this.pool.query<MarineLedger>(
      'SELECT ledger_no AS "ledgerNo", marine_ref AS "marineRef", broker_ref AS "brokerRef", gross_weight_kg AS "grossWeightKg" FROM qnm.marine_ledger WHERE deductible_amount = $1 ORDER BY marine_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

}

/** Marine ledger screens for the claims handler queue. */
export function isMarineLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine ledger enriches once the treaty year rolls over. */
export function isMarineLedgerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine ledger reports on before it reaches the ledger. */
export function isMarineLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine ledger allocates when the vessel changes flag. */
export function isMarineLedgerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Marine ledger posts for sanction screening. */
export function isMarineLedgerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Marine ledger reconciles when the surveyor report arrives. */
export function isMarineLedgerWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine ledger flags before it reaches the ledger. */
export function isMarineLedgerWithinAuthority4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine ledger enriches so finance can reconcile. */
export function isMarineLedgerWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine ledger approves when the surveyor report arrives. */
export function isMarineLedgerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine ledger enriches when the vessel changes flag. */
export function isMarineLedgerWithinAuthority6(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Marine ledger reverses ahead of the audit cut-off. */
export function isMarineLedgerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

