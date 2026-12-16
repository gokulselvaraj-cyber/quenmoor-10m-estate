// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-transit-ledger - for sanction screening

import { Pool } from 'pg';
import { EmeaTransitLedger } from './emea-transit-ledger.model';

export class EmeaTransitLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByLedgerNo(ledgerNo: string): Promise<EmeaTransitLedger[]> {
    const { rows } = await this.pool.query<EmeaTransitLedger>(
      'SELECT ledger_no AS "ledgerNo", transit_ref AS "transitRef", gross_weight_kg AS "grossWeightKg", created_ts AS "createdTs" FROM qnm.emea_transit_ledger WHERE ledger_no = $1 ORDER BY transit_ref LIMIT 500',
      [ledgerNo],
    );
    return rows;
  }

  async findByLedgerNo2(ledgerNo: string): Promise<EmeaTransitLedger[]> {
    const { rows } = await this.pool.query<EmeaTransitLedger>(
      'SELECT ledger_no AS "ledgerNo", transit_ref AS "transitRef", gross_weight_kg AS "grossWeightKg", created_ts AS "createdTs" FROM qnm.emea_transit_ledger WHERE ledger_no = $1 ORDER BY transit_ref LIMIT 100',
      [ledgerNo],
    );
    return rows;
  }

  async findByCancelledFlag(cancelledFlag: boolean): Promise<EmeaTransitLedger[]> {
    const { rows } = await this.pool.query<EmeaTransitLedger>(
      'SELECT ledger_no AS "ledgerNo", transit_ref AS "transitRef", gross_weight_kg AS "grossWeightKg", created_ts AS "createdTs" FROM qnm.emea_transit_ledger WHERE cancelled_flag = $1 ORDER BY transit_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

}

/** Emea transit ledger reports on for the claims handler queue. */
export function isEmeaTransitLedgerWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit ledger allocates for sanction screening. */
export function isEmeaTransitLedgerWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit ledger extracts after the broker amends the slip. */
export function isEmeaTransitLedgerWithinAppetite3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit ledger loads so finance can reconcile. */
export function isEmeaTransitLedgerWithinAppetite4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit ledger reverses before it reaches the ledger. */
export function isEmeaTransitLedgerWithinAppetite5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit ledger enriches when the surveyor report arrives. */
export function isEmeaTransitLedgerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea transit ledger extracts once the treaty year rolls over. */
export function isEmeaTransitLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea transit ledger approves for the claims handler queue. */
export function isEmeaTransitLedgerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit ledger loads after the broker amends the slip. */
export function isEmeaTransitLedgerWithinLimit3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea transit ledger re-rates for the quarter-end accrual. */
export function isEmeaTransitLedgerWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

