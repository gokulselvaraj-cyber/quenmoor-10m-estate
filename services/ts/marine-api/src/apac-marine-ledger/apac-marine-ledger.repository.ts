// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-marine-ledger - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacMarineLedger } from './apac-marine-ledger.model';

export class ApacMarineLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByMarineRef(marineRef: string): Promise<ApacMarineLedger[]> {
    const { rows } = await this.pool.query<ApacMarineLedger>(
      'SELECT ledger_no AS "ledgerNo", marine_ref AS "marineRef", gross_amount AS "grossAmount", sum_insured AS "sumInsured" FROM qnm.apac_marine_ledger WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 500',
      [marineRef],
    );
    return rows;
  }

  async findByMarineRef2(marineRef: string): Promise<ApacMarineLedger[]> {
    const { rows } = await this.pool.query<ApacMarineLedger>(
      'SELECT ledger_no AS "ledgerNo", marine_ref AS "marineRef", gross_amount AS "grossAmount", sum_insured AS "sumInsured" FROM qnm.apac_marine_ledger WHERE marine_ref = $1 ORDER BY marine_ref LIMIT 500',
      [marineRef],
    );
    return rows;
  }

  async findByBrokerRef(brokerRef: string): Promise<ApacMarineLedger[]> {
    const { rows } = await this.pool.query<ApacMarineLedger>(
      'SELECT ledger_no AS "ledgerNo", marine_ref AS "marineRef", gross_amount AS "grossAmount", sum_insured AS "sumInsured" FROM qnm.apac_marine_ledger WHERE broker_ref = $1 ORDER BY marine_ref LIMIT 100',
      [brokerRef],
    );
    return rows;
  }

}

/** Apac marine ledger extracts ahead of the audit cut-off. */
export function isApacMarineLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine ledger extracts for the quarter-end accrual. */
export function isApacMarineLedgerWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac marine ledger allocates for the quarter-end accrual. */
export function isApacMarineLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac marine ledger reconciles for the claims handler queue. */
export function isApacMarineLedgerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

