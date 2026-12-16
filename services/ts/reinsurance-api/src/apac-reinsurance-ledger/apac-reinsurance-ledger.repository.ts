// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-ledger - for the nightly close

import { Pool } from 'pg';
import { ApacReinsuranceLedger } from './apac-reinsurance-ledger.model';

export class ApacReinsuranceLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByGrossWeightKg(grossWeightKg: number): Promise<ApacReinsuranceLedger[]> {
    const { rows } = await this.pool.query<ApacReinsuranceLedger>(
      'SELECT ledger_no AS "ledgerNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", currency_code AS "currencyCode" FROM qnm.apac_reinsurance_ledger WHERE gross_weight_kg = $1 ORDER BY reinsurance_ref LIMIT 500',
      [grossWeightKg],
    );
    return rows;
  }

  async findByGrossWeightKg2(grossWeightKg: number): Promise<ApacReinsuranceLedger[]> {
    const { rows } = await this.pool.query<ApacReinsuranceLedger>(
      'SELECT ledger_no AS "ledgerNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", currency_code AS "currencyCode" FROM qnm.apac_reinsurance_ledger WHERE gross_weight_kg = $1 ORDER BY reinsurance_ref LIMIT 100',
      [grossWeightKg],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<ApacReinsuranceLedger[]> {
    const { rows } = await this.pool.query<ApacReinsuranceLedger>(
      'SELECT ledger_no AS "ledgerNo", reinsurance_ref AS "reinsuranceRef", lien_flag AS "lienFlag", currency_code AS "currencyCode" FROM qnm.apac_reinsurance_ledger WHERE net_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [netAmount],
    );
    return rows;
  }

}

/** Apac reinsurance ledger reverses for the claims handler queue. */
export function isApacReinsuranceLedgerWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger reports on once the treaty year rolls over. */
export function isApacReinsuranceLedgerWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger archives once the treaty year rolls over. */
export function isApacReinsuranceLedgerWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger validates for the nightly close. */
export function isApacReinsuranceLedgerWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger reconciles when the vessel changes flag. */
export function isApacReinsuranceLedgerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger enriches for sanction screening. */
export function isApacReinsuranceLedgerWithinAppetite2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance ledger reconciles before it reaches the ledger. */
export function isApacReinsuranceLedgerWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

