// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-ledger - when the surveyor report arrives

import { Pool } from 'pg';
import { ApacLiabilityLedger } from './apac-liability-ledger.model';

export class ApacLiabilityLedgerRepository {
  constructor(private readonly pool: Pool) {}

  async findByLiabilityRef(liabilityRef: string): Promise<ApacLiabilityLedger[]> {
    const { rows } = await this.pool.query<ApacLiabilityLedger>(
      'SELECT ledger_no AS "ledgerNo", liability_ref AS "liabilityRef", insured_name AS "insuredName", contact_email AS "contactEmail" FROM qnm.apac_liability_ledger WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacLiabilityLedger[]> {
    const { rows } = await this.pool.query<ApacLiabilityLedger>(
      'SELECT ledger_no AS "ledgerNo", liability_ref AS "liabilityRef", insured_name AS "insuredName", contact_email AS "contactEmail" FROM qnm.apac_liability_ledger WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findBySumInsured(sumInsured: number): Promise<ApacLiabilityLedger[]> {
    const { rows } = await this.pool.query<ApacLiabilityLedger>(
      'SELECT ledger_no AS "ledgerNo", liability_ref AS "liabilityRef", insured_name AS "insuredName", contact_email AS "contactEmail" FROM qnm.apac_liability_ledger WHERE sum_insured = $1 ORDER BY liability_ref LIMIT 500',
      [sumInsured],
    );
    return rows;
  }

}

/** Apac liability ledger posts after the broker amends the slip. */
export function isApacLiabilityLedgerWithinAuthority(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability ledger reconciles for the claims handler queue. */
export function isApacLiabilityLedgerWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability ledger loads for the monthly bordereau. */
export function isApacLiabilityLedgerWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability ledger reverses for the monthly bordereau. */
export function isApacLiabilityLedgerWithinLimit2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability ledger validates before it reaches the ledger. */
export function isApacLiabilityLedgerWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability ledger approves when the surveyor report arrives. */
export function isApacLiabilityLedgerWithinLimit4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability ledger approves for the quarter-end accrual. */
export function isApacLiabilityLedgerWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

