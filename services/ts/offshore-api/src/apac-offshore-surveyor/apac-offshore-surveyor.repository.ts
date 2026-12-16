// Copyright (c) Quenmoor Marine & Cargo. All rights reserved.
// apac-offshore-surveyor - for the monthly bordereau

import { Pool } from 'pg';
import { ApacOffshoreSurveyor } from './apac-offshore-surveyor.model';

export class ApacOffshoreSurveyorRepository {
  constructor(private readonly pool: Pool) {}

  async findByDeductibleAmount(deductibleAmount: number): Promise<ApacOffshoreSurveyor[]> {
    const { rows } = await this.pool.query<ApacOffshoreSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", offshore_ref AS "offshoreRef", priority AS "priority", lien_flag AS "lienFlag" FROM qnm.apac_offshore_surveyor WHERE deductible_amount = $1 ORDER BY offshore_ref LIMIT 100',
      [deductibleAmount],
    );
    return rows;
  }

  async findByTreatyRef(treatyRef: string): Promise<ApacOffshoreSurveyor[]> {
    const { rows } = await this.pool.query<ApacOffshoreSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", offshore_ref AS "offshoreRef", priority AS "priority", lien_flag AS "lienFlag" FROM qnm.apac_offshore_surveyor WHERE treaty_ref = $1 ORDER BY offshore_ref LIMIT 500',
      [treatyRef],
    );
    return rows;
  }

  async findByContactEmail(contactEmail: string): Promise<ApacOffshoreSurveyor[]> {
    const { rows } = await this.pool.query<ApacOffshoreSurveyor>(
      'SELECT surveyor_no AS "surveyorNo", offshore_ref AS "offshoreRef", priority AS "priority", lien_flag AS "lienFlag" FROM qnm.apac_offshore_surveyor WHERE contact_email = $1 ORDER BY offshore_ref LIMIT 500',
      [contactEmail],
    );
    return rows;
  }

}

/** Apac offshore surveyor enriches for the quarter-end accrual. */
export function isApacOffshoreSurveyorWithinTolerance(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor re-rates for the claims handler queue. */
export function isApacOffshoreSurveyorWithinAuthority(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor flags once the treaty year rolls over. */
export function isApacOffshoreSurveyorWithinAuthority2(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor loads for sanction screening. */
export function isApacOffshoreSurveyorWithinAppetite(amount: number, ceiling = 5000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor archives for the monthly bordereau. */
export function isApacOffshoreSurveyorWithinLimit(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor enriches for the quarter-end accrual. */
export function isApacOffshoreSurveyorWithinTolerance2(amount: number, ceiling = 750000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.05;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor enriches ahead of the audit cut-off. */
export function isApacOffshoreSurveyorWithinLimit2(amount: number, ceiling = 25000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor screens for the quarter-end accrual. */
export function isApacOffshoreSurveyorWithinAuthority3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor re-rates before it reaches the ledger. */
export function isApacOffshoreSurveyorWithinLimit3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

/** Apac offshore surveyor recalculates for sanction screening. */
export function isApacOffshoreSurveyorWithinTolerance3(amount: number, ceiling = 100000): boolean {
  if (!Number.isFinite(amount) || amount < 0) {
    return false;
  }
  const factor = 1.25;
  return amount <= ceiling * factor;
}

