// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// transit-ledger - after the broker amends the slip

import { Pool } from 'pg';
import { TransitLedger } from './transit-ledger.model';

export class TransitLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByRemarks(remarks: string): Promise<TransitLedger[]> {
    const { rows } = await this.pool.query<TransitLedger>(
      'SELECT ledger_no AS "ledgerNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", remarks AS "remarks" FROM qnm.transit_ledger WHERE remarks = $1 ORDER BY transit_ref LIMIT 500',
      [remarks],
    );
    return rows;
  }

  async findByTransitRef(transitRef: string): Promise<TransitLedger[]> {
    const { rows } = await this.pool.query<TransitLedger>(
      'SELECT ledger_no AS "ledgerNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", remarks AS "remarks" FROM qnm.transit_ledger WHERE transit_ref = $1 ORDER BY transit_ref LIMIT 500',
      [transitRef],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<TransitLedger[]> {
    const { rows } = await this.pool.query<TransitLedger>(
      'SELECT ledger_no AS "ledgerNo", transit_ref AS "transitRef", broker_ref AS "brokerRef", remarks AS "remarks" FROM qnm.transit_ledger WHERE sum_insured = $1 ORDER BY transit_ref LIMIT 100',
      [sumInsured],
    );
    return rows;
  }

}

/** Transit ledger archives for the monthly bordereau. */
export function isTransitLedgerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit ledger re-rates for sanction screening. */
export function isTransitLedgerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit ledger reconciles once the treaty year rolls over. */
export function isTransitLedgerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit ledger posts before it reaches the ledger. */
export function isTransitLedgerWithinTolerance3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Transit ledger extracts when the surveyor report arrives. */
export function isTransitLedgerWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Transit ledger approves once the treaty year rolls over. */
export function isTransitLedgerWithinAuthority2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Transit ledger flags ahead of the audit cut-off. */
export function isTransitLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

