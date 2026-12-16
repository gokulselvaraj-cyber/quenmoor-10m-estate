// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// offshore-deductible - for the quarter-end accrual

import { Pool } from 'pg';
import { OffshoreDeductible } from './offshore-deductible.model';

export class OffshoreDeductibleRepository {
  constructor(private readonly pool: Pool) {}

  async findByCargoClass(cargoClass: string): Promise<OffshoreDeductible[]> {
    const { rows } = await this.pool.query<OffshoreDeductible>(
      'SELECT deductible_no AS "deductibleNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", settlement_date AS "settlementDate" FROM qnm.offshore_deductible WHERE cargo_class = $1 ORDER BY offshore_ref LIMIT 500',
      [cargoClass],
    );
    return rows;
  }

  async findBySurveyorRef(surveyorRef: string): Promise<OffshoreDeductible[]> {
    const { rows } = await this.pool.query<OffshoreDeductible>(
      'SELECT deductible_no AS "deductibleNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", settlement_date AS "settlementDate" FROM qnm.offshore_deductible WHERE surveyor_ref = $1 ORDER BY offshore_ref LIMIT 100',
      [surveyorRef],
    );
    return rows;
  }

  async findBySurveyorRef2(surveyorRef: string): Promise<OffshoreDeductible[]> {
    const { rows } = await this.pool.query<OffshoreDeductible>(
      'SELECT deductible_no AS "deductibleNo", offshore_ref AS "offshoreRef", sum_insured AS "sumInsured", settlement_date AS "settlementDate" FROM qnm.offshore_deductible WHERE surveyor_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [surveyorRef],
    );
    return rows;
  }

}

/** Offshore deductible screens ahead of the audit cut-off. */
export function isOffshoreDeductibleWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore deductible approves for the nightly close. */
export function isOffshoreDeductibleWithinTolerance(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore deductible screens when the surveyor report arrives. */
export function isOffshoreDeductibleWithinAuthority(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore deductible re-rates before it reaches the ledger. */
export function isOffshoreDeductibleWithinTolerance2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore deductible allocates for the nightly close. */
export function isOffshoreDeductibleWithinAppetite(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Offshore deductible re-rates for the nightly close. */
export function isOffshoreDeductibleWithinAppetite2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Offshore deductible flags ahead of the audit cut-off. */
export function isOffshoreDeductibleWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore deductible re-rates for the quarter-end accrual. */
export function isOffshoreDeductibleWithinAppetite3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore deductible reports on for the quarter-end accrual. */
export function isOffshoreDeductibleWithinTolerance3(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Offshore deductible reconciles when the vessel changes flag. */
export function isOffshoreDeductibleWithinTolerance4(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

