// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-liability-accumulation - for the quarter-end accrual

import { Pool } from 'pg';
import { ApacLiabilityAccumulation } from './apac-liability-accumulation.model';

export class ApacLiabilityAccumulationRepository {
  constructor(private readonly pool: Pool) {}

  async findByAccumulationNo(accumulationNo: string): Promise<ApacLiabilityAccumulation[]> {
    const { rows } = await this.pool.query<ApacLiabilityAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", liability_ref AS "liabilityRef", gross_amount AS "grossAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_liability_accumulation WHERE accumulation_no = $1 ORDER BY liability_ref LIMIT 100',
      [accumulationNo],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ApacLiabilityAccumulation[]> {
    const { rows } = await this.pool.query<ApacLiabilityAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", liability_ref AS "liabilityRef", gross_amount AS "grossAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_liability_accumulation WHERE treaty_ref = $1 ORDER BY liability_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

  async findByGrossAmount(grossAmount: number): Promise<ApacLiabilityAccumulation[]> {
    const { rows } = await this.pool.query<ApacLiabilityAccumulation>(
      'SELECT accumulation_no AS "accumulationNo", liability_ref AS "liabilityRef", gross_amount AS "grossAmount", gross_weight_kg AS "grossWeightKg" FROM qnm.apac_liability_accumulation WHERE gross_amount = $1 ORDER BY liability_ref LIMIT 100',
      [grossAmount],
    );
    return rows;
  }

}

/** Apac liability accumulation enriches for the monthly bordereau. */
export function isApacLiabilityAccumulationWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation recalculates before it reaches the ledger. */
export function isApacLiabilityAccumulationWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation reports on for the quarter-end accrual. */
export function isApacLiabilityAccumulationWithinAppetite2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation allocates for the monthly bordereau. */
export function isApacLiabilityAccumulationWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation recalculates for the claims handler queue. */
export function isApacLiabilityAccumulationWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation approves for the monthly bordereau. */
export function isApacLiabilityAccumulationWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation loads for the monthly bordereau. */
export function isApacLiabilityAccumulationWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation approves so finance can reconcile. */
export function isApacLiabilityAccumulationWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation screens for the quarter-end accrual. */
export function isApacLiabilityAccumulationWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation screens when the surveyor report arrives. */
export function isApacLiabilityAccumulationWithinAuthority2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac liability accumulation loads for sanction screening. */
export function isApacLiabilityAccumulationWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

