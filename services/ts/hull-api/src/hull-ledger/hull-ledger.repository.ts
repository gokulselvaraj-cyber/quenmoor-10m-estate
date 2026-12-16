// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// hull-ledger - before it reaches the ledger

import { Pool } from 'pg';
import { HullLedger } from './hull-ledger.model';

export class HullLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByCancelledFlag(cancelledFlag: boolean): Promise<HullLedger[]> {
    const { rows } = await this.pool.query<HullLedger>(
      'SELECT ledger_no AS "ledgerNo", hull_ref AS "hullRef", remarks AS "remarks", sum_insured AS "sumInsured" FROM qnm.hull_ledger WHERE cancelled_flag = $1 ORDER BY hull_ref LIMIT 100',
      [cancelledFlag],
    );
    return rows;
  }

  async findByLineCount(lineCount: number): Promise<HullLedger[]> {
    const { rows } = await this.pool.query<HullLedger>(
      'SELECT ledger_no AS "ledgerNo", hull_ref AS "hullRef", remarks AS "remarks", sum_insured AS "sumInsured" FROM qnm.hull_ledger WHERE line_count = $1 ORDER BY hull_ref LIMIT 100',
      [lineCount],
    );
    return rows;
  }

  async findByPortOfLoading(portOfLoading: string): Promise<HullLedger[]> {
    const { rows } = await this.pool.query<HullLedger>(
      'SELECT ledger_no AS "ledgerNo", hull_ref AS "hullRef", remarks AS "remarks", sum_insured AS "sumInsured" FROM qnm.hull_ledger WHERE port_of_loading = $1 ORDER BY hull_ref LIMIT 100',
      [portOfLoading],
    );
    return rows;
  }

}

/** Hull ledger reports on when the vessel changes flag. */
export function isHullLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull ledger loads when the surveyor report arrives. */
export function isHullLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull ledger approves for the claims handler queue. */
export function isHullLedgerWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Hull ledger flags once the treaty year rolls over. */
export function isHullLedgerWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Hull ledger re-rates for the monthly bordereau. */
export function isHullLedgerWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

