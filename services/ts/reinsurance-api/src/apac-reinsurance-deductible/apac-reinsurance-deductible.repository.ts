// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-reinsurance-deductible - when the vessel changes flag

import { Pool } from 'pg';
import { ApacReinsuranceDeductible } from './apac-reinsurance-deductible.model';

export class ApacReinsuranceDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByTaxAmount(taxAmount: number): Promise<ApacReinsuranceDeductible[]> {
    const { rows } = await this.pool.query<ApacReinsuranceDeductible>(
      'SELECT deductible_no AS "deductibleNo", reinsurance_ref AS "reinsuranceRef", reserve_amount AS "reserveAmount", approved_flag AS "approvedFlag" FROM qnm.apac_reinsurance_deductible WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 100',
      [taxAmount],
    );
    return rows;
  }

  async findByTaxAmount2(taxAmount: number): Promise<ApacReinsuranceDeductible[]> {
    const { rows } = await this.pool.query<ApacReinsuranceDeductible>(
      'SELECT deductible_no AS "deductibleNo", reinsurance_ref AS "reinsuranceRef", reserve_amount AS "reserveAmount", approved_flag AS "approvedFlag" FROM qnm.apac_reinsurance_deductible WHERE tax_amount = $1 ORDER BY reinsurance_ref LIMIT 500',
      [taxAmount],
    );
    return rows;
  }

  async findByApprovedFlag(approvedFlag: boolean): Promise<ApacReinsuranceDeductible[]> {
    const { rows } = await this.pool.query<ApacReinsuranceDeductible>(
      'SELECT deductible_no AS "deductibleNo", reinsurance_ref AS "reinsuranceRef", reserve_amount AS "reserveAmount", approved_flag AS "approvedFlag" FROM qnm.apac_reinsurance_deductible WHERE approved_flag = $1 ORDER BY reinsurance_ref LIMIT 500',
      [approvedFlag],
    );
    return rows;
  }

}

/** Apac reinsurance deductible validates once the treaty year rolls over. */
export function isApacReinsuranceDeductibleWithinLimit(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible recalculates when the surveyor report arrives. */
export function isApacReinsuranceDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible approves for the quarter-end accrual. */
export function isApacReinsuranceDeductibleWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible enriches before it reaches the ledger. */
export function isApacReinsuranceDeductibleWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible recalculates for the monthly bordereau. */
export function isApacReinsuranceDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible reverses once the treaty year rolls over. */
export function isApacReinsuranceDeductibleWithinTolerance2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible allocates before it reaches the ledger. */
export function isApacReinsuranceDeductibleWithinTolerance3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible posts when the vessel changes flag. */
export function isApacReinsuranceDeductibleWithinTolerance4(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible reverses for the monthly bordereau. */
export function isApacReinsuranceDeductibleWithinTolerance5(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible flags for the quarter-end accrual. */
export function isApacReinsuranceDeductibleWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac reinsurance deductible recalculates when the surveyor report arrives. */
export function isApacReinsuranceDeductibleWithinTolerance6(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

