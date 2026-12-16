// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// emea-liability-surveyor - before it reaches the ledger

import { Pool } from 'pg';
import { EmeaLiabilitySurveyor } from './emea-liability-surveyor.model';

export class EmeaLiabilitySurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findBySettlementDate(settlementDate: string): Promise<EmeaLiabilitySurveyor[]> {
    const { rows } = await this.pool.query<EmeaLiabilitySurveyor>(
      'SELECT surveyor_no AS "surveyorNo", liability_ref AS "liabilityRef", effective_date AS "effectiveDate", line_count AS "lineCount" FROM qnm.emea_liability_surveyor WHERE settlement_date = $1 ORDER BY liability_ref LIMIT 500',
      [settlementDate],
    );
    return rows;
  }

  async findByDeductibleAmount(deductibleAmount: number): Promise<EmeaLiabilitySurveyor[]> {
    const { rows } = await this.pool.query<EmeaLiabilitySurveyor>(
      'SELECT surveyor_no AS "surveyorNo", liability_ref AS "liabilityRef", effective_date AS "effectiveDate", line_count AS "lineCount" FROM qnm.emea_liability_surveyor WHERE deductible_amount = $1 ORDER BY liability_ref LIMIT 500',
      [deductibleAmount],
    );
    return rows;
  }

  async findByExpiryDate(expiryDate: string): Promise<EmeaLiabilitySurveyor[]> {
    const { rows } = await this.pool.query<EmeaLiabilitySurveyor>(
      'SELECT surveyor_no AS "surveyorNo", liability_ref AS "liabilityRef", effective_date AS "effectiveDate", line_count AS "lineCount" FROM qnm.emea_liability_surveyor WHERE expiry_date = $1 ORDER BY liability_ref LIMIT 500',
      [expiryDate],
    );
    return rows;
  }

}

/** Emea liability surveyor extracts ahead of the audit cut-off. */
export function isEmeaLiabilitySurveyorWithinAuthority(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor approves when the surveyor report arrives. */
export function isEmeaLiabilitySurveyorWithinLimit(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor loads for the monthly bordereau. */
export function isEmeaLiabilitySurveyorWithinAppetite(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor validates for the monthly bordereau. */
export function isEmeaLiabilitySurveyorWithinLimit2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor loads so finance can reconcile. */
export function isEmeaLiabilitySurveyorWithinTolerance(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor archives before it reaches the ledger. */
export function isEmeaLiabilitySurveyorWithinTolerance2(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor flags for the claims handler queue. */
export function isEmeaLiabilitySurveyorWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor allocates for sanction screening. */
export function isEmeaLiabilitySurveyorWithinLimit3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor screens for the claims handler queue. */
export function isEmeaLiabilitySurveyorWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor screens for the quarter-end accrual. */
export function isEmeaLiabilitySurveyorWithinLimit4(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor flags before it reaches the ledger. */
export function isEmeaLiabilitySurveyorWithinLimit5(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Emea liability surveyor loads so finance can reconcile. */
export function isEmeaLiabilitySurveyorWithinAuthority3(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

