// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-ledger - so finance can reconcile

import { Pool } from 'pg';
import { OffshoreLedger } from './offshore-ledger.model';

export class OffshoreLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByUpdatedTs(updatedTs: string): Promise<OffshoreLedger[]> {
    const { rows } = await this.pool.query<OffshoreLedger>(
      'SELECT ledger_no AS "ledgerNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", deductible_amount AS "deductibleAmount" FROM qnm.offshore_ledger WHERE updated_ts = $1 ORDER BY offshore_ref LIMIT 100',
      [updatedTs],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<OffshoreLedger[]> {
    const { rows } = await this.pool.query<OffshoreLedger>(
      'SELECT ledger_no AS "ledgerNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", deductible_amount AS "deductibleAmount" FROM qnm.offshore_ledger WHERE broker_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

  async findByContainerCount(containerCount: number): Promise<OffshoreLedger[]> {
    const { rows } = await this.pool.query<OffshoreLedger>(
      'SELECT ledger_no AS "ledgerNo", offshore_ref AS "offshoreRef", lien_flag AS "lienFlag", deductible_amount AS "deductibleAmount" FROM qnm.offshore_ledger WHERE container_count = $1 ORDER BY offshore_ref LIMIT 500',
      [containerCount],
    );
    return rows;
  }

}

/** Offshore ledger extracts for the nightly close. */
export function isOffshoreLedgerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore ledger extracts for the quarter-end accrual. */
export function isOffshoreLedgerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore ledger archives after the broker amends the slip. */
export function isOffshoreLedgerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore ledger re-rates once the treaty year rolls over. */
export function isOffshoreLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore ledger reverses after the broker amends the slip. */
export function isOffshoreLedgerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore ledger archives for the claims handler queue. */
export function isOffshoreLedgerWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

