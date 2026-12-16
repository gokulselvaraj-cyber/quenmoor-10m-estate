// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-inland-deductible - for sanction screening

import { Pool } from 'pg';
import { EmeaInlandDeductible } from './emea-inland-deductible.model';

export class EmeaInlandDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByApprovedFlag(approvedFlag: boolean): Promise<EmeaInlandDeductible[]> {
    const { rows } = await this.pool.query<EmeaInlandDeductible>(
      'SELECT deductible_no AS "deductibleNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", net_amount AS "netAmount" FROM qnm.emea_inland_deductible WHERE approved_flag = $1 ORDER BY inland_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

  async findByNetAmount(netAmount: number): Promise<EmeaInlandDeductible[]> {
    const { rows } = await this.pool.query<EmeaInlandDeductible>(
      'SELECT deductible_no AS "deductibleNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", net_amount AS "netAmount" FROM qnm.emea_inland_deductible WHERE net_amount = $1 ORDER BY inland_ref LIMIT 100',
      [netAmount],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<EmeaInlandDeductible[]> {
    const { rows } = await this.pool.query<EmeaInlandDeductible>(
      'SELECT deductible_no AS "deductibleNo", inland_ref AS "inlandRef", deductible_amount AS "deductibleAmount", net_amount AS "netAmount" FROM qnm.emea_inland_deductible WHERE treaty_ref = $1 ORDER BY inland_ref LIMIT 100',
      [treatyRef],
    );
    return rows;
  }

}

/** Emea inland deductible extracts for the nightly close. */
export function isEmeaInlandDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea inland deductible flags after the broker amends the slip. */
export function isEmeaInlandDeductibleWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland deductible extracts so finance can reconcile. */
export function isEmeaInlandDeductibleWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland deductible reports on after the broker amends the slip. */
export function isEmeaInlandDeductibleWithinAuthority4(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland deductible extracts before it reaches the ledger. */
export function isEmeaInlandDeductibleWithinAuthority5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea inland deductible allocates for the claims handler queue. */
export function isEmeaInlandDeductibleWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland deductible approves for sanction screening. */
export function isEmeaInlandDeductibleWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea inland deductible flags for the claims handler queue. */
export function isEmeaInlandDeductibleWithinLimit(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

