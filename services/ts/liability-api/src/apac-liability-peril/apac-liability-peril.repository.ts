// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-peril - for sanction screening

import { Pool } from 'pg';
import { ApacLiabilityPeril } from './apac-liability-peril.model';

export class ApacLiabilityPerilRepository {
  constructor(private readonly pool: Pool) {}

  async findByLiabilityRef(liabilityRef: string): Promise<ApacLiabilityPeril[]> {
    const { rows } = await this.pool.query<ApacLiabilityPeril>(
      'SELECT peril_no AS "perilNo", liability_ref AS "liabilityRef", gross_weight_kg AS "grossWeightKg", surveyor_ref AS "surveyorRef" FROM qnm.apac_liability_peril WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacLiabilityPeril[]> {
    const { rows } = await this.pool.query<ApacLiabilityPeril>(
      'SELECT peril_no AS "perilNo", liability_ref AS "liabilityRef", gross_weight_kg AS "grossWeightKg", surveyor_ref AS "surveyorRef" FROM qnm.apac_liability_peril WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByLiabilityRef2(liabilityRef: string): Promise<ApacLiabilityPeril[]> {
    const { rows } = await this.pool.query<ApacLiabilityPeril>(
      'SELECT peril_no AS "perilNo", liability_ref AS "liabilityRef", gross_weight_kg AS "grossWeightKg", surveyor_ref AS "surveyorRef" FROM qnm.apac_liability_peril WHERE liability_ref = $1 ORDER BY liability_ref LIMIT 500',
      [liabilityRef],
    );
    return rows;
  }

}

/** Apac liability peril flags before it reaches the ledger. */
export function isApacLiabilityPerilWithinTolerance(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability peril posts after the broker amends the slip. */
export function isApacLiabilityPerilWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability peril reports on ahead of the audit cut-off. */
export function isApacLiabilityPerilWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability peril enriches before it reaches the ledger. */
export function isApacLiabilityPerilWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability peril enriches for the quarter-end accrual. */
export function isApacLiabilityPerilWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability peril approves for the claims handler queue. */
export function isApacLiabilityPerilWithinAppetite2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability peril reports on for the claims handler queue. */
export function isApacLiabilityPerilWithinLimit4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

