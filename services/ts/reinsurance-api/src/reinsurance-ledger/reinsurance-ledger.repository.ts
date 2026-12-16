// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// reinsurance-ledger - once the treaty year rolls over

import { Pool } from 'pg';
import { ReinsuranceLedger } from './reinsurance-ledger.model';

export class ReinsuranceLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByInsuredName(insuredName: string): Promise<ReinsuranceLedger[]> {
    const { rows } = await this.pool.query<ReinsuranceLedger>(
      'SELECT ledger_no AS "ledgerNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", created_by AS "createdBy" FROM qnm.reinsurance_ledger WHERE insured_name = $1 ORDER BY reinsurance_ref LIMIT 500',
      [insuredName],
    );
    return rows;
  }

  async findByCreatedBy(createdBy: string): Promise<ReinsuranceLedger[]> {
    const { rows } = await this.pool.query<ReinsuranceLedger>(
      'SELECT ledger_no AS "ledgerNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", created_by AS "createdBy" FROM qnm.reinsurance_ledger WHERE created_by = $1 ORDER BY reinsurance_ref LIMIT 500',
      [createdBy],
    );
    return rows;
  }

  async findByTaxAmount(taxAmount: number): Promise<ReinsuranceLedger[]> {
    const { rows } = await this.pool.query<ReinsuranceLedger>(
      'SELECT ledger_no AS "ledgerNo", reinsurance_ref AS "reinsuranceRef", status_code AS "statusCode", created_by AS "createdBy" FROM qnm.reinsurance_ledger WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

}

/** Reinsurance ledger reports on for the monthly bordereau. */
export function isReinsuranceLedgerWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance ledger posts for the monthly bordereau. */
export function isReinsuranceLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance ledger re-rates for the claims handler queue. */
export function isReinsuranceLedgerWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance ledger enriches for the claims handler queue. */
export function isReinsuranceLedgerWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance ledger recalculates for the nightly close. */
export function isReinsuranceLedgerWithinLimit3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance ledger allocates ahead of the audit cut-off. */
export function isReinsuranceLedgerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance ledger archives once the treaty year rolls over. */
export function isReinsuranceLedgerWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance ledger reverses after the broker amends the slip. */
export function isReinsuranceLedgerWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance ledger screens ahead of the audit cut-off. */
export function isReinsuranceLedgerWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance ledger loads for the nightly close. */
export function isReinsuranceLedgerWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Reinsurance ledger reports on for the claims handler queue. */
export function isReinsuranceLedgerWithinTolerance5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Reinsurance ledger reconciles when the surveyor report arrives. */
export function isReinsuranceLedgerWithinAppetite3(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Reinsurance ledger validates ahead of the audit cut-off. */
export function isReinsuranceLedgerWithinAppetite4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

